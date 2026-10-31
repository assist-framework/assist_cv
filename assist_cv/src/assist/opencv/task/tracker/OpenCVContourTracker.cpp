#include <assist/opencv/task/tracker/OpenCVContourTracker.h>
#include <assist/core/ObjectFactory.h>

#include <opencv2/imgproc.hpp>

namespace assist::opencv {

OpenCVContourTracker::OpenCVContourTracker()
    : d_image(_init("image", "Single-channel segmentation slice"))
    , p_min(_init(1, "color_min", "Minimum included intensity"))
    , p_max(_init(255, "color_max", "Maximum included intensity"))
    , p_contour(_init(-1, "contour", "Contour index, or -1 for all contours"))
    , d_out(_init(std::vector<Vec2d>{}, "out", "Contour pixel coordinates"))
{
    addRequirementsConnected({&d_image});
    addInputModification({&d_image, &p_min, &p_max, &p_contour});
}

OpenCVContourTracker::~OpenCVContourTracker() {
    get_modification_policy().delInput(&d_image);
    get_modification_policy().delInput(&p_min);
    get_modification_policy().delInput(&p_max);
    get_modification_policy().delInput(&p_contour);
}

void OpenCVContourTracker::execute() {
    auto & output = d_out.beginEdit();
    output.clear();
    if (d_image.isConnected()) {
        const auto & image = d_image.getValue();
        if (!image.empty() && image.channels() == 1 && (image.depth() == 1 || image.depth() == 2)) {
            const int format = image.depth() == 1 ? CV_8UC1 : CV_16UC1;
            cv::Mat pixels(static_cast<int>(image.height()), static_cast<int>(image.width()), format,
                           const_cast<unsigned char *>(image.data()));
            cv::Mat mask;
            cv::inRange(pixels, cv::Scalar(p_min.getValue()), cv::Scalar(p_max.getValue()), mask);
            std::vector<std::vector<cv::Point>> contours;
            cv::findContours(mask, contours, cv::RETR_LIST, cv::CHAIN_APPROX_NONE);
            const int selected = p_contour.getValue();
            for (std::size_t i = 0; i < contours.size(); ++i) {
                if (selected >= 0 && static_cast<std::size_t>(selected) != i) continue;
                for (const auto & point : contours[i]) output.emplace_back(point.x, point.y);
            }
        }
    }
    d_out.endEdit();
}

static int registration = core::ObjectFactory::RegisterObject().add<OpenCVContourTracker>();

} // namespace assist::opencv
