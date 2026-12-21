#include <assist/opencv/task/filter/OpenCVUndistortFilter.h>
#include <assist/core/ObjectFactory.h>

#include <opencv2/calib3d.hpp>

namespace assist::opencv::filter {

OpenCVUndistortFilter::OpenCVUndistortFilter()
    : d_projectionMatrix(_init("projectionMatrix", "Projection matrix from camera calibration"))
    , p_distortionCoefficients(_init(std::vector<double>{}, "distortionCoefficients", "OpenCV lens distortion coefficients"))
{
    addRequirementsConnected({&d_projectionMatrix});
    addInputModification({&d_projectionMatrix, &p_distortionCoefficients});
}

OpenCVUndistortFilter::~OpenCVUndistortFilter() {
    get_modification_policy().delInput(&d_projectionMatrix);
    get_modification_policy().delInput(&p_distortionCoefficients);
}

void OpenCVUndistortFilter::apply(const cv::Mat & imageFrom, cv::Mat & imageDest) {
    imageDest.release();
    if (!d_projectionMatrix.isConnected() || imageFrom.empty()) return;
    const auto & coefficients = p_distortionCoefficients.getValue();
    if (coefficients.empty()) return;

    // Keep the historical path: decompose a 3x4 float projection matrix,
    // then pass the same float intrinsics and distortion to cv::undistort.
    const auto & matrix = d_projectionMatrix.getValue().getMatrix();
    cv::Mat projection(3, 4, CV_32F);
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            projection.at<float>(row, col) = static_cast<float>(matrix[row][col]);
    cv::Mat intrinsic, rotation, translation;
    cv::decomposeProjectionMatrix(projection, intrinsic, rotation, translation);
    cv::Mat distortion(static_cast<int>(coefficients.size()), 1, CV_32F);
    for (std::size_t i = 0; i < coefficients.size(); ++i)
        distortion.at<float>(static_cast<int>(i), 0) = static_cast<float>(coefficients[i]);
    cv::undistort(imageFrom, imageDest, intrinsic, distortion);
}

static int registration = core::ObjectFactory::RegisterObject().add<OpenCVUndistortFilter>();

} // namespace assist::opencv::filter
