#pragma once

#include <assist/opencv/task/BaseOpenCVFilter.h>
#include <assist/core/type/Vec.h>

#include <opencv2/core.hpp>
#include <string>
#include <vector>

namespace assist::opencv::filter {

/** Native typed-image equivalent of the historic OpenCVPatchMatch. */
class OpenCVPatchMatchFilter : public BaseOpenCVFilter {
public:
    static const char* getDescription() {
        return "Locate image regions matching templates loaded from a directory and output match coordinates.";
    }

    core::Params<std::string> p_templates;
    core::Params<double> p_threshold;
    core::Params<int> p_nmatches;
    core::DataOut<std::vector<Vec2i>> d_matches;

    OpenCVPatchMatchFilter();
    ~OpenCVPatchMatchFilter() override;

protected:
    void apply(const cv::Mat& input, cv::Mat& output) override;

private:
    void reloadTemplatesIfNeeded();
    std::string m_cachedDirectory;
    std::vector<cv::Mat> m_templates;
};

} // namespace assist::opencv::filter
