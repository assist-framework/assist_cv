#include <assist/opencv/task/filter/OpenCVHoughCircleImageFilter.h>
#include <assist/core/ObjectFactory.h>

#include <algorithm>
#include <stdexcept>

namespace assist::opencv::filter {

OpenCVHoughCircleImageFilter::OpenCVHoughCircleImageFilter()
    : p_distpoint(_init(1.0, "distpoint", "Minimum center separation"))
    , p_cany(_init(200.0, "cany", "Upper Canny threshold"))
    , p_center(_init(100.0, "center", "Minimum Hough center accumulator"))
    , p_minradius(_init(1.0, "minradius", "Minimum candidate radius"))
    , p_maxradius(_init(10.0, "maxradius", "Maximum candidate radius"))
    , d_centers(_init("centers", "Detected image-space circle centers"))
{
    addInputModification({&p_distpoint, &p_cany, &p_center,
                          &p_minradius, &p_maxradius});
}

void OpenCVHoughCircleImageFilter::apply(const cv::Mat& input, cv::Mat& output)
{
    if (input.empty()) {
        output.release();
        d_centers.setValue({});
        return;
    }

    cv::Mat mono;
    if (input.channels() == 1)
        mono = input;
    else if (input.channels() == 3)
        cv::cvtColor(input, mono, cv::COLOR_BGR2GRAY);
    else if (input.channels() == 4)
        cv::cvtColor(input, mono, cv::COLOR_BGRA2GRAY);
    else
        throw std::runtime_error("OpenCVHoughCircleImageFilter expects 1/3/4 image channels");
    if (mono.depth() != CV_8U)
        mono.convertTo(mono, CV_8U);

    cv::GaussianBlur(mono, mono, cv::Size(9, 9), 2.0, 2.0);
    std::vector<cv::Vec3f> circles;
    cv::HoughCircles(mono, circles, cv::HOUGH_GRADIENT, 2.0,
                     std::max(1.0, p_distpoint.getValue()),
                     std::max(1.0, p_cany.getValue()),
                     std::max(1.0, p_center.getValue()),
                     std::max(0, static_cast<int>(p_minradius.getValue())),
                     std::max(0, static_cast<int>(p_maxradius.getValue())));

    cv::cvtColor(mono, output, cv::COLOR_GRAY2BGR);
    std::vector<Vec2i> detected;
    detected.reserve(circles.size());
    for (const cv::Vec3f& c : circles) {
        const cv::Point pos(cvRound(c[0]), cvRound(c[1]));
        const int radius = cvRound(c[2]);
        detected.emplace_back(pos.x, pos.y);
        cv::circle(output, pos, 1, cv::Scalar(0, 100, 100), 3, cv::LINE_AA);
        cv::circle(output, pos, radius, cv::Scalar(255, 0, 255), 3, cv::LINE_AA);
    }
    d_centers.setValue(detected);
}

int OpenCVHoughCircleImageFilterClass = core::ObjectFactory::RegisterObject()
    .add<OpenCVHoughCircleImageFilter>(
        "Detect circular image markers, return image-space centers and an owning"
        " BGR visualization image. Compatible with native OpenCV filter chains.");

} // namespace assist::opencv::filter
