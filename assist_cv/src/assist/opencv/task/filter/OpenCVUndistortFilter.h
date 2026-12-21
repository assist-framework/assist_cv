#pragma once

#include <assist/opencv/task/BaseOpenCVFilter.h>
#include <assist/image/data/ProjectionTypes.h>

namespace assist::opencv::filter {

// Reimplementation of the historical projection-matrix based undistortion.
class OpenCVUndistortFilter final : public BaseOpenCVFilter {
public:
    core::DataLinkIn<image::ProjectionMatrixData> d_projectionMatrix;
    core::Params<std::vector<double>> p_distortionCoefficients;

    OpenCVUndistortFilter();
    ~OpenCVUndistortFilter() override;

    static const char * getDescription() {
        return "Undistort an OpenCV image using the intrinsics decomposed from its projection matrix";
    }

protected:
    void apply(const cv::Mat & imageFrom, cv::Mat & imageDest) override;
};

} // namespace assist::opencv::filter
