#include <assist/opencv/task/filter/OpenCVPatchMatchFilter.h>
#include <assist/core/ObjectFactory.h>
#include <assist/core/helper/FileRepository.h>

#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>

#include <algorithm>
#include <filesystem>
#include <iostream>
#include <stdexcept>

namespace assist::opencv::filter {
namespace {

cv::Mat asBgr8(const cv::Mat& src) {
    cv::Mat eight, result;
    if (src.depth() == CV_8U)
        eight = src;
    else
        src.convertTo(eight, CV_8U);
    if (eight.channels() == 1)
        cv::cvtColor(eight, result, cv::COLOR_GRAY2BGR);
    else if (eight.channels() == 4)
        cv::cvtColor(eight, result, cv::COLOR_BGRA2BGR);
    else if (eight.channels() == 3)
        result = eight;
    else
        throw std::runtime_error("OpenCVPatchMatchFilter expects 1, 3 or 4 channels");
    return result;
}

} // namespace

OpenCVPatchMatchFilter::OpenCVPatchMatchFilter()
    : p_templates(_init(std::string(), "templates", "Directory containing template images"))
    , p_threshold(_init(0.001, "threshold", "Normalized square-difference threshold [0..1]"))
    , p_nmatches(_init(3, "nmatches", "Maximum matches per template"))
    , d_matches(_init("matches", "Matched top-left image coordinates"))
{
    addInputModification({&p_templates, &p_threshold, &p_nmatches});
}

OpenCVPatchMatchFilter::~OpenCVPatchMatchFilter() {
    // Registered inputs must be disconnected before their Params members
    // are destroyed. Otherwise Policy::~Policy() may dereference stale inputs
    // while RootContext::clear() destroys the scene.
    get_modification_policy().delInput(&p_templates);
    get_modification_policy().delInput(&p_threshold);
    get_modification_policy().delInput(&p_nmatches);
}

void OpenCVPatchMatchFilter::reloadTemplatesIfNeeded() {
    // A template collection is a reusable input asset, not a path relative to
    // the scene's writable working directory. Resolve virtual Assets/... names
    // through the same repository as Filename-based image sources.
    const std::string requested = p_templates.getValue();
    const std::string directory = requested.empty()
        ? std::string()
        : core::helper::FileRepository::getFullPath(requested);
    if (requested == m_cachedDirectory)
        return;
    m_cachedDirectory = requested;
    m_templates.clear();
    if (requested.empty())
        return;
    std::error_code ec;
    if (!std::filesystem::is_directory(directory, ec)) {
        // External data restoration is handled separately; no fictitious match.
        std::cerr << "[OpenCVPatchMatchFilter] Missing template directory: "
                  << requested << "\n";
        return;
    }
    std::vector<std::filesystem::path> candidates;
    for (const auto& item : std::filesystem::directory_iterator(directory, ec)) {
        if (item.is_regular_file())
            candidates.push_back(item.path());
    }
    std::sort(candidates.begin(), candidates.end());
    for (const auto& path : candidates) {
        cv::Mat img = cv::imread(path.string(), cv::IMREAD_UNCHANGED);
        if (!img.empty())
            m_templates.push_back(asBgr8(img).clone());
    }
}

void OpenCVPatchMatchFilter::apply(const cv::Mat& input, cv::Mat& output) {
    if (input.empty()) {
        output.release();
        d_matches.setValue({});
        return;
    }
    reloadTemplatesIfNeeded();
    output = asBgr8(input).clone();
    std::vector<Vec2i> matches;
    for (const cv::Mat& templ : m_templates) {
        if (templ.empty() || templ.cols > output.cols || templ.rows > output.rows)
            continue;

        cv::Mat result;
        cv::matchTemplate(output, templ, result, cv::TM_SQDIFF_NORMED);
        // TM_SQDIFF_NORMED already produces normalized scores. Normalizing
        // again would force an artificial zero even for wholly bad matches.
        // A valid result can also be empty for degenerate input dimensions.
        if (result.empty())
            continue;
        for (int index = 0; index < std::max(0, p_nmatches.getValue()); ++index) {
            double minValue = 1.0;
            cv::Point minPoint;
            cv::minMaxLoc(result, &minValue, nullptr, &minPoint, nullptr);
            if (minValue > p_threshold.getValue())
                break;
            matches.emplace_back(minPoint.x, minPoint.y);
            cv::rectangle(output, minPoint,
                          cv::Point(minPoint.x + templ.cols, minPoint.y + templ.rows),
                          cv::Scalar(0, 255, 255), 2);
            // Suppress an entire neighborhood (not just a 2px outline).
            const cv::Rect duplicateArea(
                std::max(0, minPoint.x - templ.cols / 2),
                std::max(0, minPoint.y - templ.rows / 2),
                std::min(result.cols - std::max(0, minPoint.x - templ.cols / 2),
                         templ.cols),
                std::min(result.rows - std::max(0, minPoint.y - templ.rows / 2),
                         templ.rows));
            if (duplicateArea.width > 0 && duplicateArea.height > 0)
                result(duplicateArea).setTo(1.0f);
        }
    }
    d_matches.setValue(matches);
}

int OpenCVPatchMatchFilterClass = core::ObjectFactory::RegisterObject()
    .add<OpenCVPatchMatchFilter>();

} // namespace assist::opencv::filter
