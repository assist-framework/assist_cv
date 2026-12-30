#include <assist/opencv/task/tracker/OpenCVContourTracker.h>
#include <assist/core/ObjectFactory.h>

#include <opencv2/imgproc.hpp>

namespace assist::opencv {

OpenCVContourTracker::OpenCVContourTracker()
    : d_image(_init("image", "Single-channel segmentation slice"))
    , p_min(_init(1, "color_min", "Minimum included intensity"))
    , p_max(_init(255, "color_max", "Maximum included intensity"))
    , p_rgb_min(_init(Vec3i(0,0,0), "rgb_color_min", "Minimum accepted RGB channels for color segmentation"))
    , p_rgb_max(_init(Vec3i(255,255,255), "rgb_color_max", "Maximum accepted RGB channels for color segmentation"))
    , p_grayscale(_init(false, "grayscale", "Convert color images to grayscale before intensity selection"))
    , p_contour(_init(-1, "contour", "Contour index, or -1 for all contours"))
    , d_out(_init(std::vector<Vec2d>{}, "out", "Contour pixel coordinates"))
{
    addRequirementsConnected({&d_image});
    addInputModification({&d_image, &p_min, &p_max, &p_rgb_min, &p_rgb_max, &p_grayscale, &p_contour});
}

OpenCVContourTracker::~OpenCVContourTracker() {
    get_modification_policy().delInput(&d_image);
    get_modification_policy().delInput(&p_min);
    get_modification_policy().delInput(&p_max);
    get_modification_policy().delInput(&p_rgb_min);
    get_modification_policy().delInput(&p_rgb_max);
    get_modification_policy().delInput(&p_grayscale);
    get_modification_policy().delInput(&p_contour);
}

void OpenCVContourTracker::execute() {
    auto & output = d_out.beginEdit();
    output.clear();
    if (d_image.isConnected()) {
        const auto & image = d_image.getValue();
        if (!image.empty() && (image.depth() == 1 || image.depth() == 2)) {
            cv::Mat mask;
            auto * bytes = const_cast<unsigned char *>(image.data());
            const int width = static_cast<int>(image.width());
            const int height = static_cast<int>(image.height());
            if (image.channels() == 1) {
                // Preserve the original 8/16-bit monochrome tracking path.
                const int format = image.depth() == 1 ? CV_8UC1 : CV_16UC1;
                cv::Mat pixels(height, width, format, bytes);
                cv::inRange(pixels, cv::Scalar(p_min.getValue()), cv::Scalar(p_max.getValue()), mask);
            } else if (image.depth() == 1 && (image.channels() == 3 || image.channels() == 4)) {
                // Convert the historical RGB color threshold to OpenCV's BGR(A)
                // channel order. This is a real binary segmentation mask,
                // suitable for findContours without changing RGB pixels.
                const bool alpha = image.channels() == 4;
                cv::Mat pixels(height, width, alpha ? CV_8UC4 : CV_8UC3, bytes);
                if (p_grayscale.getValue()) {
                    // Legacy contour trackers followed the nonzero grayscale
                    // pixels of the preceding filters, not an RGB box mask.
                    cv::Mat gray;
                    cv::cvtColor(pixels, gray, alpha ? cv::COLOR_BGRA2GRAY : cv::COLOR_BGR2GRAY);
                    cv::inRange(gray, cv::Scalar(p_min.getValue()), cv::Scalar(p_max.getValue()), mask);
                } else {
                    const Vec3i & lo = p_rgb_min.getValue();
                    const Vec3i & hi = p_rgb_max.getValue();
                    cv::inRange(pixels,
                                cv::Scalar(lo[2], lo[1], lo[0], 0),
                                cv::Scalar(hi[2], hi[1], hi[0], 255), mask);
                }
            }
            if (!mask.empty()) {
            std::vector<std::vector<cv::Point>> contours;
            cv::findContours(mask, contours, cv::RETR_LIST, cv::CHAIN_APPROX_NONE);
            const int selected = p_contour.getValue();
            for (std::size_t i = 0; i < contours.size(); ++i) {
                if (selected >= 0 && static_cast<std::size_t>(selected) != i) continue;
                for (const auto & point : contours[i]) output.emplace_back(point.x, point.y);
            }
            }
        }
    }
    d_out.endEdit();
}

static int registration = core::ObjectFactory::RegisterObject().add<OpenCVContourTracker>();

} // namespace assist::opencv
