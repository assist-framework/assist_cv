#include <assist/opencv/task/tracker/OpenCVReplayContourTracker.h>
#include <assist/core/ObjectFactory.h>

#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/video/tracking.hpp>

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iostream>

namespace assist::opencv {

OpenCVReplayContourTracker::OpenCVReplayContourTracker()
    : p_seed(_init(core::Filename(), "seed", "Reference image with a green contour"))
    , p_max_points(_init(256u, "maxPoints", "Maximum number of contour samples"))
    , d_image(_init("image", "Current replay frame"))
    , d_corners(_init("corners", "World-space corners of the image plane"))
    , d_pixels(_init(std::vector<Vec2d>{}, "pixels", "Tracked image coordinates"))
    , d_positions(_init(std::vector<Vec3d>{}, "positions", "Tracked world-space plane coordinates")) {
    addInputModification({&p_seed, &p_max_points, &d_image, &d_corners});
}

OpenCVReplayContourTracker::~OpenCVReplayContourTracker() {
    auto & policy = get_modification_policy();
    policy.delInput(&p_seed);
    policy.delInput(&p_max_points);
    policy.delInput(&d_image);
    policy.delInput(&d_corners);
}

bool OpenCVReplayContourTracker::initialize(const cv::Mat & frame) {
    const cv::Mat seed = cv::imread(p_seed.getValue().getFullPath(), cv::IMREAD_COLOR);
    if (seed.empty() || seed.size() != frame.size()) {
        if (!m_seed_error_reported) {
            std::cerr << "[ReplayContour] Reference image is missing or does not match the video resolution: "
                      << p_seed.getValue().getFullPath() << '\n';
            m_seed_error_reported = true;
        }
        return false;
    }

    cv::Mat mask;
    cv::inRange(seed, cv::Scalar(0, 45, 0), cv::Scalar(0, 255, 80), mask);
    std::vector<std::vector<cv::Point>> contours;
    cv::findContours(mask, contours, cv::RETR_LIST, cv::CHAIN_APPROX_NONE);
    const auto largest = std::max_element(contours.begin(), contours.end(),
        [](const auto & a, const auto & b) { return a.size() < b.size(); });
    if (largest == contours.end() || largest->empty()) {
        if (!m_seed_error_reported) {
            std::cerr << "[ReplayContour] No green initial contour in "
                      << p_seed.getValue().getFullPath() << '\n';
            m_seed_error_reported = true;
        }
        return false;
    }

    // The annotated liver silhouette may contain several disconnected arcs.
    // Keep all significant arcs; selecting only the longest loses most of the
    // image constraint in the Paris replay.
    const std::size_t minimumArc = std::max<std::size_t>(8, largest->size() / 10);
    std::size_t total = 0;
    for (const auto & contour : contours)
        if (contour.size() >= minimumArc) total += contour.size();
    const std::size_t limit = std::max(1u, p_max_points.getValue());
    const std::size_t stride = std::max<std::size_t>(1, (total + limit - 1) / limit);
    m_points.clear();
    for (const auto & contour : contours) {
        if (contour.size() < minimumArc) continue;
        for (std::size_t i = 0; i < contour.size(); i += stride)
            m_points.emplace_back(contour[i].x, contour[i].y);
    }
    if (std::getenv("ASSIST_REPLAY_CONTOUR_DIAGNOSTIC"))
        std::cout << "[ReplayContour] initialized points=" << m_points.size()
                  << " frame=" << frame.cols << 'x' << frame.rows << '\n';
    cv::cvtColor(seed, m_previous, cv::COLOR_BGR2GRAY);
    return m_initialized = true;
}

void OpenCVReplayContourTracker::update() {
    if (!d_image.isConnected() || !d_corners.isConnected()) return;
    const cv::Mat & frame = d_image.getValue().asCVMat();
    if (frame.empty()) return;
    if (!m_initialized && !initialize(frame)) return;

    const long imageModification = d_image.getLinked()->getNbModification();
    if (imageModification != m_last_image_modification) {
        cv::Mat current;
        if (frame.channels() == 1) current = frame;
        else if (frame.channels() == 3) cv::cvtColor(frame, current, cv::COLOR_BGR2GRAY);
        else if (frame.channels() == 4) cv::cvtColor(frame, current, cv::COLOR_BGRA2GRAY);
        else return;
        if (current.depth() != CV_8U || current.size() != m_previous.size()) return;

        std::vector<cv::Point2f> next;
        std::vector<unsigned char> valid;
        std::vector<float> error;
        cv::calcOpticalFlowPyrLK(m_previous, current, m_points, next, valid, error,
                                 cv::Size(16, 16), 4);
        for (std::size_t i = 0; i < m_points.size(); ++i)
            if (valid[i] && std::isfinite(next[i].x) && std::isfinite(next[i].y))
                m_points[i] = next[i];
        m_previous = current.clone();
        m_last_image_modification = imageModification;
        ++m_frames;
        if (std::getenv("ASSIST_REPLAY_CONTOUR_DIAGNOSTIC") && m_frames % 10 == 0)
            std::cout << "[ReplayContour] frame=" << m_frames << " points=" << m_points.size()
                      << " first=" << m_points.front().x << ',' << m_points.front().y << '\n';
    }

    const auto & corners = d_corners.getValue();
    const float width = static_cast<float>(frame.cols);
    const float height = static_cast<float>(frame.rows);
    auto & pixels = d_pixels.beginEdit();
    auto & positions = d_positions.beginEdit();
    pixels.clear();
    positions.clear();
    pixels.reserve(m_points.size());
    positions.reserve(m_points.size());
    for (const cv::Point2f & point : m_points) {
        pixels.emplace_back(point.x, point.y);
        positions.push_back(corners.getP00() + corners.getX() * (point.x / width)
                            + corners.getY() * (point.y / height));
    }
    d_positions.endEdit();
    d_pixels.endEdit();
}

static int registration = core::ObjectFactory::RegisterObject().add<OpenCVReplayContourTracker>();

} // namespace assist::opencv
