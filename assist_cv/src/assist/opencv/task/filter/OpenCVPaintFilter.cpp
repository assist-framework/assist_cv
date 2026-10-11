#include <assist/opencv/task/filter/OpenCVPaintFilter.h>
#include <assist/core/ObjectFactory.h>

#include <algorithm>

namespace assist::opencv::filter {

OpenCVPaintFilter::OpenCVPaintFilter()
    : p_color(_init(Vec3i(0, 255, 0), "color", "RGB brush color"))
    , p_radius(_init(6, "radius", "Brush radius in pixels"))
    , p_brushPosition(_init(Vec2i(0, 0), "brushPosition", "Brush x,y position"))
    , p_paint(_init("Paint", "Paint a stroke at brushPosition"))
    , p_clear(_init("Clear", "Clear the persistent paint mask"))
{
    p_paint.add_callback([this]() { paint(); });
    p_clear.add_callback([this]() { clear(); });
}

void OpenCVPaintFilter::paint()
{
    {
        std::lock_guard<std::mutex> guard(m_mutex);
        if (m_rgbMask.empty())
            return; // A valid input image is required to establish the canvas size.
        const Vec2i p = p_brushPosition.getValue();
        const Vec3i c = p_color.getValue();
        const int radius = std::max(0, p_radius.getValue());
        cv::circle(m_rgbMask, cv::Point(p[0], p[1]), radius,
                   cv::Scalar(c[2], c[1], c[0]), cv::FILLED, cv::LINE_8);
    }
    execute();
}

void OpenCVPaintFilter::clear()
{
    {
        std::lock_guard<std::mutex> guard(m_mutex);
        if (!m_rgbMask.empty())
            m_rgbMask.setTo(cv::Scalar::all(0));
    }
    execute();
}

void OpenCVPaintFilter::apply(const cv::Mat& input, cv::Mat& output)
{
    if (input.empty()) {
        output.release();
        return;
    }
    if (input.channels() == 1)
        cv::cvtColor(input, output, cv::COLOR_GRAY2BGR);
    else if (input.channels() == 4)
        cv::cvtColor(input, output, cv::COLOR_BGRA2BGR);
    else if (input.channels() == 3)
        input.copyTo(output);
    else
        throw std::runtime_error("OpenCVPaintFilter requires 1, 3 or 4 input channels");

    std::lock_guard<std::mutex> guard(m_mutex);
    if (m_rgbMask.size() != output.size()) {
        m_rgbMask = cv::Mat::zeros(output.size(), CV_8UC3);
    }
    cv::Mat binary;
    cv::cvtColor(m_rgbMask, binary, cv::COLOR_BGR2GRAY);
    m_rgbMask.copyTo(output, binary);
}

int OpenCVPaintFilterClass = core::ObjectFactory::RegisterObject()
    .add<OpenCVPaintFilter>(
        "Paint persistent color strokes on an OpenCV image using the Paint/Clear"
        " buttons and editable brush position, RGB color and radius.");

} // namespace assist::opencv::filter
