#pragma once

#include <SofaUserInteraction/Controller.h>
#include <sofa/type/Mat.h>
#include <sofa/defaulttype/RigidTypes.h>
#include <opencvplugin/BaseOpenCVViewer.h>
#include <sofa/simulation/AnimateBeginEvent.h>

#include <Eigen/Eigen>
#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>

#if CV_MAJOR_VERSION >= 3
namespace cv {
template <typename T>
using vector = std::vector<T>;
}
#endif

namespace sofa {

namespace opencvplugin {

namespace viewer {

class OpenCVChessboardCalibration : public sofa::component::controller::Controller {
   public:
    SOFA_CLASS(OpenCVChessboardCalibration, sofa::component::controller::Controller);

    Data<SchedulerData> d_acquisitionScheduler;
    Data<ImageData> d_image;
    Data<type::Vec2u> d_chessboardDimensions;
    Data<IntrinsicMatrixData> d_intrinsicMatrix;

    Data<ImageData> d_savedImages;
    Data<double> d_reprojectionError;
    Data<double> d_squareSize;
    Data<double> d_scale;
    Data<TrackBar> d_imageId;

    DataCallback c_acquireImage;
    DataCallback c_imageId;

    OpenCVChessboardCalibration()
        : d_acquisitionScheduler(initData(&d_acquisitionScheduler, "scheduler", "Link to scheduler"))
        , d_image(initData(&d_image, "image", "Link to image"))
        , d_chessboardDimensions(initData(&d_chessboardDimensions, type::Vec2u(0, 0), "chessboardDimensions", "chessboardDimensions in widith and height"))
        , d_intrinsicMatrix(initData(&d_intrinsicMatrix, "intrinsicMatrix", "Intrinsic matrix ouput"))
        , d_savedImages(initData(&d_savedImages, "savedImages", "Saved images"))
        , d_reprojectionError(initData(&d_reprojectionError, 0.0, "reprojectionError", "Reprojection RMS error output of the camera calibration"))
        , d_squareSize(initData(&d_squareSize, 1.0, "squareSize", "Size of a chessboard square size. It's unit determines the calibration unit-to-pixel."))
        , d_scale(initData(&d_scale, 1.0, "scale", "Scale images before performing camera calibration. Important when using high resolution cameras."))
        , d_imageId(initData(&d_imageId, "imageId", "image id")) {
        c_acquireImage.addInputs({&d_acquisitionScheduler});
        c_acquireImage.addCallback(std::bind(&OpenCVChessboardCalibration::acquireImage, this));

        c_imageId.addInput(&d_imageId);
        c_imageId.addCallback([=]() {
            if (d_imageId.getValue() < m_dataset.m_images.size()) d_savedImages.setValue(ImageData(m_dataset.m_images[d_imageId.getValue()]));
        });
    }

    void init() {
        /** Get chessboard dimensions */
        m_chessboard_dims = cv::Size(d_chessboardDimensions.getValue()[0], d_chessboardDimensions.getValue()[1]);

        /** Process scaling parameter */
        if (d_scale.getValue() <= 0.0) d_scale.setValue(1.0);  // negative or zero m_scale factor

        /** Create array with each corner position in the object frame */
        for (int i = 0; i < m_chessboard_dims.height; i++) {
            for (int j = 0; j < m_chessboard_dims.width; j++) {
                m_chessboard_pts.push_back(cv::Point3f(float(j * d_squareSize.getValue()), float(i * d_squareSize.getValue()), 0));
            }
        }
    }

    void acquireImage() {
        const cv::Mat& img = d_image.getValue().getImage();
        if (img.cols == 0 || img.rows == 0) {
            std::cerr << "[ERROR] calibration requested nut no image was found" << std::endl;
            return;
        }

        if (d_chessboardDimensions.getValue()[0] == 0 || d_chessboardDimensions.getValue()[1] == 0) {
            std::cerr << "[ERROR] Please specify the dimensions of the chessboard" << std::endl;
            return;
        }

        cv::Mat gray;
        cv::cvtColor(img, gray, cv::COLOR_BGR2GRAY);

        d_imageId.getValue().setInterval(0, m_dataset.m_images.size(), 1);

        if (!parseChessboardImage(gray)) {
            std::cerr << "Image discarded, chessboard corners were not found" << std::endl;
        }

        if (m_dataset.m_images.size() >= 3) doCalibration();
    }

    bool parseChessboardImage(const cv::Mat& src) {
        // Resize and scaling is needed when using high-resolution images
        cv::Mat scaled_src;
        const double& scale = d_scale.getValue();
        cv::resize(src, scaled_src, cv::Size(std::ceil(src.cols * scale), std::ceil(src.rows * scale)));

        // Find chessboard corners in image
        std::vector<cv::Point2f> corner_pts;
        bool corner_check = cv::findChessboardCorners(scaled_src, m_chessboard_dims, corner_pts, cv::CALIB_CB_ADAPTIVE_THRESH | cv::CALIB_CB_FAST_CHECK | cv::CALIB_CB_NORMALIZE_IMAGE);

        if (corner_check) {
            cv::TermCriteria criteria(cv::TermCriteria::EPS | cv::TermCriteria::COUNT, 30, 0.001);

            // Scale back corner position to the original dimension
            for (unsigned i = 0; i < corner_pts.size(); i++) {
                corner_pts[i].x = corner_pts[i].x / scale;
                corner_pts[i].y = corner_pts[i].y / scale;
            }

            // refining pixel coordinates for given 2d points.
            cv::cornerSubPix(scaled_src, corner_pts, cv::Size(5, 5), cv::Size(-1, -1), criteria);

            // Store points for calibration phase
            m_dataset.addSample(scaled_src, corner_pts, m_chessboard_pts);
        }
        return corner_check;
    }

    void doCalibration() {
        if (m_dataset.m_images.empty()) return;

        cv::Size imgSize = cv::Size(d_image.getValue().height(), d_image.getValue().width());

        type::Mat3x3 cameraMatrix  = d_intrinsicMatrix.getValue().getCameraMatrix();
        sofa::type::vector<double> distCoeffs = d_intrinsicMatrix.getValue().getDistortionCoefficients();

        cv::Mat cvCameraMatrix, cvDistCoeffs, R, T;

        // if intrinsic matrix is already defined, use it as a guess
        cvCameraMatrix = sofa2cv<3,3>(cameraMatrix);
        cvDistCoeffs = sofa2cv(distCoeffs);

        double rms;
        /** Try to use intrinsic as a first guess */
        try {
            rms = cv::calibrateCamera(m_dataset.m_objectFeatures, m_dataset.m_imageFeatures, imgSize, cvCameraMatrix, cvDistCoeffs, R, T, cv::CALIB_USE_INTRINSIC_GUESS);
        } catch (cv::Exception& e) {
            const char* err_msg = e.what();
            std::cout << "[Warning] OpenCV exception caught: " << err_msg << std::endl;
            std::cout << "Calibrating without intrinsic guess" << std::endl;

            rms = cv::calibrateCamera(m_dataset.m_objectFeatures, m_dataset.m_imageFeatures, imgSize, cvCameraMatrix, cvDistCoeffs, R, T);
        }

        // Copy matrix to SOFA
        cv2sofa<3,3>(cvCameraMatrix, cameraMatrix);
        cv2sofa(cvDistCoeffs, distCoeffs);

        d_intrinsicMatrix.setValue(IntrinsicMatrixData(cameraMatrix, distCoeffs));
        d_reprojectionError.setValue(rms);
    }

   private:
    CalibrationDataset m_dataset;
    // Constant vectors of chessboard parameters
    std::vector<cv::Point3f> m_chessboard_pts;
    cv::Size m_chessboard_dims;
};

}  // namespace viewer

}  // namespace opencvplugin

}  // namespace sofa
