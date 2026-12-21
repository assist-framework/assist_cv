#include <assist/opencv/task/tracker/OpenCVThresholdTracker.h>
#include <assist/core/ObjectFactory.h>
#include <assist/opencv/data/BaseOpenCVData.h>

#include <opencv2/imgproc.hpp>

namespace assist::opencv {

OpenCVThresholdTracker::OpenCVThresholdTracker()
    : d_image(_init("image", "Input image"))
    , p_value(_init(0, "value", "Threshold value"))
    , p_threshold_type(_init(0, "threshold_type", "OpenCV threshold type"))
    , d_out(_init(std::vector<Vec2d>{}, "out", "Nonzero pixel coordinates in scan order"))
{
    addRequirementsConnected({&d_image});
    addInputModification({&d_image, &p_value, &p_threshold_type});
}

OpenCVThresholdTracker::~OpenCVThresholdTracker() {
    get_modification_policy().delInput(&d_image);
    get_modification_policy().delInput(&p_value);
    get_modification_policy().delInput(&p_threshold_type);
}

void OpenCVThresholdTracker::execute() {
    if (!d_image.isConnected() || d_image.getValue().empty()) return;
    const auto & image = d_image.getValue();
    if (image.depth() != 1 && image.depth() != 2) return;
    auto & output = d_out.beginEdit();
    output.clear();
    cv::Mat gray;
    const int format = CV_MAKETYPE(image.depth() == 1 ? CV_8U : CV_16U,
                                   static_cast<int>(image.channels()));
    cv::Mat pixels(static_cast<int>(image.height()), static_cast<int>(image.width()),
                   format, const_cast<unsigned char *>(image.data()));
    copyToGray(pixels, gray);
    if (!gray.empty() && (gray.depth() == CV_8U || gray.depth() == CV_16U)) {
        cv::Mat thresholded;
        cv::threshold(gray, thresholded, p_value.getValue(), 255, p_threshold_type.getValue());
        std::vector<cv::Point> points;
        cv::findNonZero(thresholded, points);
        output.reserve(points.size());
        for (const auto & point : points) output.emplace_back(point.x, point.y);
    }
    d_out.endEdit();
}

static int registration = core::ObjectFactory::RegisterObject().add<OpenCVThresholdTracker>();

} // namespace assist::opencv
