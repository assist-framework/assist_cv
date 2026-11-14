#pragma once

#include <assist/opencv/task/BaseOpenCVFilter.h>
#include <assist/core/type/Vec.h>

#include <opencv2/imgproc.hpp>
#include <vector>

namespace assist::opencv::filter {

/**
 * An owning-image variant of the historical OpenCVHoughCircleTracker.
 *
 * The old tracker requires separate writable destinations for both "out" and
 * "circimg".  This native filter instead owns its processed image output and
 * its detected centers, making it usable in a typed TS filter pipeline.
 */
class OpenCVHoughCircleImageFilter : public BaseOpenCVFilter {
public:
    static const char* getDescription() {
        return "Find circles in an image and publish their center coordinates along with a diagnostic image.";
    }

    core::Params<double> p_distpoint;
    core::Params<double> p_cany;
    core::Params<double> p_center;
    core::Params<double> p_minradius;
    core::Params<double> p_maxradius;
    core::DataOut<std::vector<Vec2i>> d_centers;

    OpenCVHoughCircleImageFilter();
    ~OpenCVHoughCircleImageFilter() override;

protected:
    void apply(const cv::Mat& imageFrom, cv::Mat& imageDest) override;
};

/** Native replacement for the historical OpenCVBlobTracker. */
class OpenCVBlobImageFilter : public BaseOpenCVFilter {
public:
    static const char* getDescription() {
        return "Detect blobs by area and convexity, publish their centers and annotated image.";
    }

    core::Params<bool> p_filterByArea;
    core::Params<double> p_minArea;
    core::Params<double> p_maxArea;
    core::Params<double> p_minDistBetweenBlobs;
    core::Params<bool> p_filterByConvexity;
    core::Params<double> p_minConvexity;
    core::Params<double> p_maxConvexity;
    core::DataOut<std::vector<Vec2i>> d_centers;

    OpenCVBlobImageFilter();
    ~OpenCVBlobImageFilter() override;

protected:
    void apply(const cv::Mat& input, cv::Mat& output) override;
};

} // namespace assist::opencv::filter
