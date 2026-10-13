#pragma once

#include <assist/opencv/task/BaseOpenCVFilter.h>
#include <assist/core/type/Vec.h>
#include <assist/utils/data/Button.h>

#include <opencv2/imgproc.hpp>
#include <mutex>

namespace assist::opencv::filter {

/**
 * Native replacement for legacy interactive OpenCVPaintFilter.
 * Keeps a persistent RGB paint mask across video frames.  A brush stroke is
 * applied by setting brushPosition/color/radius and pressing the Paint button.
 * The mask is reset explicitly with the Clear button or if image size changes.
 */
class OpenCVPaintFilter : public BaseOpenCVFilter {
public:
    static const char* getDescription() {
        return "Paint colored strokes with a configurable brush onto a persistent image mask.";
    }

    core::Params<Vec3i> p_color;
    core::Params<int> p_radius;
    core::Params<Vec2i> p_brushPosition;
    core::Params<utils::Button> p_paint;
    core::Params<utils::Button> p_clear;

    OpenCVPaintFilter();

protected:
    void apply(const cv::Mat& imageFrom, cv::Mat& imageDest) override;

private:
    void paint();
    void clear();

    cv::Mat m_rgbMask;
    std::mutex m_mutex;
};

} // namespace assist::opencv::filter
