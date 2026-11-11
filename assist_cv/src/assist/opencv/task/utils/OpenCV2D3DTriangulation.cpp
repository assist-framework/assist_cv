#include <assist/core/ObjectFactory.h>
#include <assist/opencv/task/utils/OpenCV2D3DTriangulation.h>
#include <assist/image/data/ImageFactory.h>
#include <algorithm>
#include <cmath>

namespace assist::opencv::utils  {

int OpenCV2D3DTriangulationClass= core::ObjectFactory::RegisterObject()
.add<OpenCV2D3DTriangulation>();

OpenCVStereoFeatureTriangulation::OpenCVStereoFeatureTriangulation()
    : d_image1(_init("image1", "First original stereo camera image"))
    , d_image2(_init("image2", "Second original stereo camera image"))
    , p_intrinsic1(_init(Vec4d(1.0, 1.0, 0.0, 0.0), "intrinsic1", "Camera 1: fx fy cx cy"))
    , p_intrinsic2(_init(Vec4d(1.0, 1.0, 0.0, 0.0), "intrinsic2", "Camera 2: fx fy cx cy"))
    , d_points1(_init(std::vector<Vec2d>{}, "points1", "Accepted feature coordinates in first image"))
    , d_points2(_init(std::vector<Vec2d>{}, "points2", "Corresponding accepted coordinates in second image"))
    , d_points3D(_init(std::vector<Vec3d>{}, "points3D", "Triangulated 3D positions in relative stereo coordinates"))
    , d_fundamentalMatrix(_init(std::vector<double>{}, "fundamentalMatrix", "RANSAC fundamental matrix, row-major"))
{
    addRequirementsConnected({&d_image1, &d_image2});
    addInputModification({&d_image1, &d_image2, &p_intrinsic1, &p_intrinsic2});
}

OpenCVStereoFeatureTriangulation::~OpenCVStereoFeatureTriangulation() {
    auto& policy = get_modification_policy();
    policy.delInput(&d_image1);
    policy.delInput(&d_image2);
    policy.delInput(&p_intrinsic1);
    policy.delInput(&p_intrinsic2);
}

void OpenCVStereoFeatureTriangulation::execute() {
    // Always invalidate previous reconstruction before reprocessing new images.
    d_points1.setValue(std::vector<Vec2d>{});
    d_points2.setValue(std::vector<Vec2d>{});
    d_points3D.setValue(std::vector<Vec3d>{});
    d_fundamentalMatrix.setValue(std::vector<double>{});
    if (!d_image1.isConnected() || !d_image2.isConnected()) return;
    const cv::Mat first = d_image1.getValue().asCVMat();
    const cv::Mat second = d_image2.getValue().asCVMat();
    if (first.empty() || second.empty()) return; // Inputs can arrive sequentially.

    const auto k1 = p_intrinsic1.getValue();
    const auto k2 = p_intrinsic2.getValue();
    if (k1[0] <= 0.0 || k1[1] <= 0.0 || k2[0] <= 0.0 || k2[1] <= 0.0) return;
    const cv::Mat K1 = (cv::Mat_<double>(3,3) << k1[0],0,k1[2], 0,k1[1],k1[3], 0,0,1);
    const cv::Mat K2 = (cv::Mat_<double>(3,3) << k2[0],0,k2[2], 0,k2[1],k2[3], 0,0,1);
    cv::Mat gray1, gray2;
    if (first.channels() == 1) gray1 = first;
    else cv::cvtColor(first, gray1, first.channels() == 4 ? cv::COLOR_BGRA2GRAY : cv::COLOR_BGR2GRAY);
    if (second.channels() == 1) gray2 = second;
    else cv::cvtColor(second, gray2, second.channels() == 4 ? cv::COLOR_BGRA2GRAY : cv::COLOR_BGR2GRAY);

    auto sift = cv::SIFT::create(2500);
    std::vector<cv::KeyPoint> key1, key2;
    cv::Mat desc1, desc2;
    sift->detectAndCompute(gray1, cv::noArray(), key1, desc1);
    sift->detectAndCompute(gray2, cv::noArray(), key2, desc2);
    if (desc1.empty() || desc2.empty()) return;
    cv::BFMatcher matcher(cv::NORM_L2);
    std::vector<std::vector<cv::DMatch>> neighbors;
    matcher.knnMatch(desc1, desc2, neighbors, 2);
    std::vector<cv::Point2f> pixel1, pixel2;
    for (const auto& pair : neighbors) {
        if (pair.size() < 2 || pair[0].distance >= 0.75f * pair[1].distance) continue;
        pixel1.push_back(key1[pair[0].queryIdx].pt);
        pixel2.push_back(key2[pair[0].trainIdx].pt);
    }
    if (pixel1.size() < 8) return;

    cv::Mat fundamentalMask;
    cv::Mat F = cv::findFundamentalMat(pixel1, pixel2, cv::FM_RANSAC, 2.0, 0.999, fundamentalMask);
    if (F.rows != 3 || F.cols != 3 || cv::countNonZero(fundamentalMask) < 8) return;
    F.convertTo(F, CV_64F);
    std::vector<double> fundamentalValues;
    fundamentalValues.reserve(9);
    for (int r = 0; r < 3; ++r)
        for (int c = 0; c < 3; ++c)
            fundamentalValues.push_back(F.at<double>(r,c));
    d_fundamentalMatrix.setValue(fundamentalValues);

    // These original images carry intrinsics but not the manually selected
    // stereo correspondences. Estimate pose from robust feature matches;
    // the translation recovered by OpenCV is normalized (unknown scale).
    std::vector<cv::Point2f> normalized1, normalized2;
    cv::undistortPoints(pixel1, normalized1, K1, cv::noArray());
    cv::undistortPoints(pixel2, normalized2, K2, cv::noArray());
    cv::Mat essentialMask;
    cv::Mat E = cv::findEssentialMat(normalized1, normalized2,
                                     cv::Mat::eye(3,3,CV_64F), cv::RANSAC,
                                     0.999, 0.003, essentialMask);
    if (E.rows != 3 || E.cols != 3) return;
    cv::Mat R, t;
    const int validPose = cv::recoverPose(E, normalized1, normalized2,
                                          cv::Mat::eye(3,3,CV_64F), R, t, essentialMask);
    if (validPose < 4) return;
    std::vector<cv::Point2f> accepted1, accepted2;
    std::vector<cv::Point2f> acceptedPixels1, acceptedPixels2;
    for (std::size_t i = 0; i < normalized1.size(); ++i) {
        if (!essentialMask.at<unsigned char>(static_cast<int>(i))) continue;
        accepted1.push_back(normalized1[i]);
        accepted2.push_back(normalized2[i]);
        acceptedPixels1.push_back(pixel1[i]);
        acceptedPixels2.push_back(pixel2[i]);
    }
    if (accepted1.size() < 4) return;
    const cv::Mat P1 = cv::Mat::eye(3,4,CV_64F);
    cv::Mat P2;
    cv::hconcat(R, t, P2);
    cv::Mat homogeneous;
    cv::triangulatePoints(P1, P2, accepted1, accepted2, homogeneous);
    homogeneous.convertTo(homogeneous, CV_64F);
    std::vector<Vec2d> outputPixels1, outputPixels2;
    std::vector<Vec3d> output3D;
    for (int i = 0; i < homogeneous.cols; ++i) {
        const double w = homogeneous.at<double>(3,i);
        if (!std::isfinite(w) || std::abs(w) < 1e-12) continue;
        const double x = homogeneous.at<double>(0,i)/w;
        const double y = homogeneous.at<double>(1,i)/w;
        const double z = homogeneous.at<double>(2,i)/w;
        if (!std::isfinite(x) || !std::isfinite(y) || !std::isfinite(z)) continue;
        outputPixels1.emplace_back(acceptedPixels1[i].x, acceptedPixels1[i].y);
        outputPixels2.emplace_back(acceptedPixels2[i].x, acceptedPixels2[i].y);
        output3D.emplace_back(x,y,z);
    }
    d_points1.setValue(outputPixels1);
    d_points2.setValue(outputPixels2);
    d_points3D.setValue(output3D);
    std::cout << "[STEREO] candidate_matches=" << pixel1.size()
              << " fundamental_inliers=" << cv::countNonZero(fundamentalMask)
              << " triangulated_points=" << output3D.size()
              << " scale=relative" << std::endl;
}

int OpenCVStereoFeatureTriangulationRegistration = core::ObjectFactory::RegisterObject()
    .add<OpenCVStereoFeatureTriangulation>();
}
