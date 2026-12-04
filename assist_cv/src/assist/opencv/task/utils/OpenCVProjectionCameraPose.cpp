#include <assist/opencv/task/utils/OpenCVProjectionCameraPose.h>

#include <assist/core/ObjectFactory.h>
#include <opencv2/calib3d.hpp>

#include <cmath>

namespace assist::opencv::utils {

OpenCVProjectionCameraPose::OpenCVProjectionCameraPose()
    : d_projection(_init("projection", "Historical 3x4 camera projection matrix"))
    , d_cameraPose(_init("cameraPose", "Rigid camera pose, including the legacy orientation convention")) {
    addRequirementsConnected({&d_projection, &d_cameraPose});
    addInputModification({&d_projection});
}

OpenCVProjectionCameraPose::~OpenCVProjectionCameraPose() {
    get_modification_policy().delInput(&d_projection);
}

void OpenCVProjectionCameraPose::execute() {
    if (!d_projection.isConnected()) return;
    const auto& P = d_projection.getValue().getMatrix();
    cv::Mat projection(3, 4, CV_32F);
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            projection.at<float>(row, col) = static_cast<float>(P[row][col]);

    cv::Mat intrinsic, rotation, homogeneousCenter;
    cv::decomposeProjectionMatrix(projection, intrinsic, rotation, homogeneousCenter);
    const double w = homogeneousCenter.at<float>(3);
    if (!std::isfinite(w) || std::abs(w) < 1e-12) return;

    Rigid pose;
    auto& center = pose.getCenter();
    for (int i = 0; i < 3; ++i)
        center[i] = static_cast<double>(homogeneousCenter.at<float>(i)) / w;

    Mat3x3d R;
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 3; ++col)
            R[row][col] = rotation.at<float>(row, col);
    auto& orientation = pose.getOrientation();
    orientation.fromMatrix(R.transposed());
    orientation *= Quat(Vec3d(0, 1, 0), -M_PI) * Quat(Vec3d(0, 0, 1), -M_PI);
    d_cameraPose.setValue(pose);
}

static int registration = core::ObjectFactory::RegisterObject().add<OpenCVProjectionCameraPose>();

} // namespace assist::opencv::utils
