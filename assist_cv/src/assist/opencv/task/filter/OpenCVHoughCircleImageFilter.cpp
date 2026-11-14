#include <assist/opencv/task/filter/OpenCVHoughCircleImageFilter.h>
#include <assist/core/ObjectFactory.h>

#include <algorithm>
#include <stdexcept>
#include <opencv2/features2d.hpp>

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

OpenCVHoughCircleImageFilter::~OpenCVHoughCircleImageFilter()
{
    auto& policy = get_modification_policy();
    policy.delInput(&p_distpoint);
    policy.delInput(&p_cany);
    policy.delInput(&p_center);
    policy.delInput(&p_minradius);
    policy.delInput(&p_maxradius);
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
    .add<OpenCVHoughCircleImageFilter>();

OpenCVBlobImageFilter::OpenCVBlobImageFilter()
    : p_filterByArea(_init(true, "filterByArea", "Filter detected blobs by pixel area"))
    , p_minArea(_init(40.0, "minArea", "Minimum blob area"))
    , p_maxArea(_init(60.0, "maxArea", "Maximum blob area"))
    , p_minDistBetweenBlobs(_init(15.0, "minDistBetweenBlobs", "Minimum distance between blob centers"))
    , p_filterByConvexity(_init(true, "filterByConvexity", "Filter blobs by convexity"))
    , p_minConvexity(_init(0.08, "minConvexity", "Minimum convexity"))
    , p_maxConvexity(_init(1.0, "maxConvexity", "Maximum convexity"))
    , d_centers(_init("centers", "Detected blob center coordinates"))
{
    addInputModification({&p_filterByArea, &p_minArea, &p_maxArea,
                          &p_minDistBetweenBlobs, &p_filterByConvexity,
                          &p_minConvexity, &p_maxConvexity});
}

OpenCVBlobImageFilter::~OpenCVBlobImageFilter()
{
    auto& policy = get_modification_policy();
    policy.delInput(&p_filterByArea);
    policy.delInput(&p_minArea);
    policy.delInput(&p_maxArea);
    policy.delInput(&p_minDistBetweenBlobs);
    policy.delInput(&p_filterByConvexity);
    policy.delInput(&p_minConvexity);
    policy.delInput(&p_maxConvexity);
}

void OpenCVBlobImageFilter::apply(const cv::Mat& input, cv::Mat& output)
{
    if (input.empty()) {
        output.release();
        d_centers.setValue({});
        return;
    }

    cv::Mat gray;
    if (input.channels() == 1)
        gray = input;
    else if (input.channels() == 3)
        cv::cvtColor(input, gray, cv::COLOR_BGR2GRAY);
    else if (input.channels() == 4)
        cv::cvtColor(input, gray, cv::COLOR_BGRA2GRAY);
    else
        throw std::runtime_error("OpenCVBlobImageFilter expects 1, 3 or 4 image channels");
    if (gray.depth() != CV_8U)
        gray.convertTo(gray, CV_8U);

    cv::SimpleBlobDetector::Params parameters;
    parameters.filterByArea = p_filterByArea.getValue();
    parameters.minArea = static_cast<float>(std::max(0.0, p_minArea.getValue()));
    parameters.maxArea = static_cast<float>(std::max(p_maxArea.getValue(), p_minArea.getValue() + 1.0));
    parameters.minDistBetweenBlobs = static_cast<float>(std::max(0.0, p_minDistBetweenBlobs.getValue()));
    parameters.filterByConvexity = p_filterByConvexity.getValue();
    parameters.minConvexity = static_cast<float>(std::clamp(p_minConvexity.getValue(), 0.0, 1.0));
    parameters.maxConvexity = static_cast<float>(std::clamp(p_maxConvexity.getValue(), static_cast<double>(parameters.minConvexity), 1.0));
    parameters.filterByCircularity = false;
    parameters.filterByInertia = false;
    parameters.filterByColor = false;

    const auto detector = cv::SimpleBlobDetector::create(parameters);
    std::vector<cv::KeyPoint> keypoints;
    detector->detect(gray, keypoints);
    std::vector<Vec2i> centers;
    centers.reserve(keypoints.size());
    for (const auto& keypoint : keypoints)
        centers.emplace_back(cvRound(keypoint.pt.x), cvRound(keypoint.pt.y));
    d_centers.setValue(centers);
    cv::drawKeypoints(gray, keypoints, output, cv::Scalar(0, 0, 255),
                      cv::DrawMatchesFlags::DRAW_RICH_KEYPOINTS);
}

int OpenCVBlobImageFilterClass = core::ObjectFactory::RegisterObject()
    .add<OpenCVBlobImageFilter>();

} // namespace assist::opencv::filter
