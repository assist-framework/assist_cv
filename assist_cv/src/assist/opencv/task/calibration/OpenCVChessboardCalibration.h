#pragma once

#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/image/data/ProjectionTypes.h>
#include <assist/opencv/data/OpenCVImageData.h>
#include <assist/utils/data/Button.h>
#include <opencv2/core.hpp>
#include <opencv2/core/types.hpp>
#include <vector>

namespace assist::opencv::calibration {

// Live counterpart of the historical OpenCVChessboardCalibration. An image is
// captured only when the user presses Acquire; loading a scene never samples
// a camera or manufactures calibration observations.
class OpenCVChessboardCalibration final : public core::SimpleTaskNode {
public:
    core::DataLinkIn<OpenCVImageData> d_image;
    core::Params<Vec2u> p_chessboardDimensions;
    core::Params<double> p_squareSize;
    core::Params<double> p_scale;
    core::Params<image::IntrinsicMatrixData> p_initialIntrinsic;
    core::Params<utils::Button> p_acquire;
    core::Params<utils::Button> p_clear;
    core::DataOut<image::IntrinsicMatrixData> d_intrinsicMatrix;
    core::DataOut<OpenCVImageData> d_savedImage;
    core::DataOut<int> d_usedViews;
    core::DataOut<double> d_reprojectionError;

    OpenCVChessboardCalibration();
    void acquireImage();
    void clearImages();
    static const char* getDescription() {
        return "Capture live checkerboard views on request and calibrate camera intrinsics from measured corners";
    }

private:
    void calibrate();
    std::vector<std::vector<cv::Point2f>> m_imagePoints;
    cv::Size m_imageSize;
};

} // namespace assist::opencv::calibration
