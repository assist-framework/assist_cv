#include <assist/opencv/task/calibration/OpenCVChessboardCalibration.h>
#include <assist/core/ObjectFactory.h>
#include <opencv2/calib3d.hpp>
#include <opencv2/imgproc.hpp>
#include <cmath>
#include <iostream>

namespace assist::opencv::calibration {

OpenCVChessboardCalibration::OpenCVChessboardCalibration()
    : d_image(_init("image", "Current camera image"))
    , p_chessboardDimensions(_init(Vec2u(8, 6), "chessboardDimensions", "Number of inner corners across and down"))
    , p_squareSize(_init(0.024, "squareSize", "Checkerboard square width in scene units"))
    , p_scale(_init(1.0, "scale", "Detection scale for large camera frames"))
    , p_initialIntrinsic(_init(image::IntrinsicMatrixData{}, "initialIntrinsic", "Camera intrinsics and distortion used as the initial guess"))
    , p_acquire(_init("Acquire", "Capture the current checkerboard image"))
    , p_clear(_init("Clear", "Discard captured checkerboard views"))
    , d_intrinsicMatrix(_init("intrinsicMatrix", "Estimated camera intrinsics and distortion"))
    , d_savedImage(_init("savedImage", "Most recent accepted checkerboard image"))
    , d_usedViews(_init(0, "usedViews", "Number of accepted checkerboard views"))
    , d_reprojectionError(_init(0.0, "reprojectionError", "Calibration reprojection RMS in pixels"))
{
    d_intrinsicMatrix.setValue(p_initialIntrinsic.getValue());
    p_initialIntrinsic.add_callback([this]() {
        if (m_imagePoints.empty())
            d_intrinsicMatrix.setValue(p_initialIntrinsic.getValue());
    });
    p_acquire.add_callback([this]() { acquireImage(); });
    p_clear.add_callback([this]() { clearImages(); });
}

void OpenCVChessboardCalibration::clearImages() {
    m_imagePoints.clear();
    m_imageSize = {};
    d_usedViews.setValue(0);
    d_reprojectionError.setValue(0.0);
    d_intrinsicMatrix.setValue(p_initialIntrinsic.getValue());
    d_savedImage.beginEdit().asCVMat().release();
    d_savedImage.endEdit();
}

void OpenCVChessboardCalibration::acquireImage() {
    if (!d_image.isConnected() || d_image.getValue().empty()) {
        std::cerr << "[CHESSBOARD] No camera image available for capture" << std::endl;
        return;
    }
    const auto dimensions = p_chessboardDimensions.getValue();
    const double scale = p_scale.getValue();
    if (dimensions[0] < 2 || dimensions[1] < 2 ||
        p_squareSize.getValue() <= 0.0 || scale <= 0.0) {
        std::cerr << "[CHESSBOARD] Invalid checkerboard dimensions, square size or scale" << std::endl;
        return;
    }
    const cv::Mat& input = d_image.getValue().asCVMat();
    cv::Mat gray;
    if (input.channels() == 1) gray = input;
    else if (input.channels() == 3) cv::cvtColor(input, gray, cv::COLOR_BGR2GRAY);
    else if (input.channels() == 4) cv::cvtColor(input, gray, cv::COLOR_BGRA2GRAY);
    else {
        std::cerr << "[CHESSBOARD] Unsupported image channel count" << std::endl;
        return;
    }
    if (gray.depth() != CV_8U) {
        std::cerr << "[CHESSBOARD] Expected 8-bit camera pixels" << std::endl;
        return;
    }
    if (!m_imagePoints.empty() && gray.size() != m_imageSize) {
        std::cerr << "[CHESSBOARD] Camera resolution changed; clear acquired views first" << std::endl;
        return;
    }
    cv::Mat detectionImage;
    if (scale == 1.0) detectionImage = gray;
    else cv::resize(gray, detectionImage, cv::Size(), scale, scale, cv::INTER_LINEAR);
    std::vector<cv::Point2f> corners;
    if (!cv::findChessboardCorners(detectionImage,
            cv::Size(static_cast<int>(dimensions[0]), static_cast<int>(dimensions[1])),
            corners, cv::CALIB_CB_ADAPTIVE_THRESH | cv::CALIB_CB_NORMALIZE_IMAGE)) {
        std::cerr << "[CHESSBOARD] No checkerboard found in captured image" << std::endl;
        return;
    }
    cv::cornerSubPix(detectionImage, corners, cv::Size(5, 5), cv::Size(-1, -1),
                     cv::TermCriteria(cv::TermCriteria::EPS | cv::TermCriteria::COUNT, 30, 0.001));
    for (auto& corner : corners) {
        corner.x = static_cast<float>(corner.x / scale);
        corner.y = static_cast<float>(corner.y / scale);
    }
    m_imageSize = gray.size();
    m_imagePoints.push_back(std::move(corners));
    d_usedViews.setValue(static_cast<int>(m_imagePoints.size()));
    d_savedImage.beginEdit().asCVMat() = input.clone();
    d_savedImage.endEdit();
    calibrate();
}

void OpenCVChessboardCalibration::calibrate() {
    const auto dimensions = p_chessboardDimensions.getValue();
    const double squareSize = p_squareSize.getValue();
    std::vector<cv::Point3f> board;
    for (unsigned y = 0; y < dimensions[1]; ++y)
        for (unsigned x = 0; x < dimensions[0]; ++x)
            board.emplace_back(static_cast<float>(x * squareSize),
                               static_cast<float>(y * squareSize), 0.0f);
    std::vector<std::vector<cv::Point3f>> objectPoints(m_imagePoints.size(), board);
    const auto& initial = p_initialIntrinsic.getValue();
    cv::Mat K = (cv::Mat_<double>(3, 3) << initial.getFx(), initial.getS(), initial.getX0(),
                0.0, initial.getFy(), initial.getY0(), 0.0, 0.0, 1.0);
    cv::Mat D = cv::Mat::zeros(5, 1, CV_64F);
    const auto initialDistortion = initial.getDistortionCoefficients();
    for (int i = 0; i < 5 && i < static_cast<int>(initialDistortion.size()); ++i)
        D.at<double>(i, 0) = initialDistortion[static_cast<std::size_t>(i)];
    try {
        std::vector<cv::Mat> rotations, translations;
        const double rms = cv::calibrateCamera(objectPoints, m_imagePoints, m_imageSize,
                K, D, rotations, translations);
        if (!std::isfinite(rms) || !cv::checkRange(K) || !cv::checkRange(D)) {
            std::cerr << "[CHESSBOARD] Non-finite calibration result" << std::endl;
            return;
        }
        std::vector<double> distortion;
        distortion.reserve(D.total());
        for (int i = 0; i < static_cast<int>(D.total()); ++i)
            distortion.push_back(D.at<double>(i));
        Mat3x3d matrix;
        for (int row = 0; row < 3; ++row)
            for (int col = 0; col < 3; ++col)
                matrix[row][col] = K.at<double>(row, col);
        d_intrinsicMatrix.setValue(image::IntrinsicMatrixData(matrix, distortion));
        d_reprojectionError.setValue(rms);
    } catch (const cv::Exception& error) {
        std::cerr << "[CHESSBOARD] Calibration failed: " << error.what() << std::endl;
    }
}

static int OpenCVChessboardCalibrationRegistration =
    core::ObjectFactory::RegisterObject().add<OpenCVChessboardCalibration>();

} // namespace assist::opencv::calibration
