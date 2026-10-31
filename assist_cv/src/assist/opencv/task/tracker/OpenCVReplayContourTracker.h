#pragma once

#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/core/type/FileName.h>
#include <assist/image/data/ProjectionTypes.h>
#include <assist/opencv/data/OpenCVImageData.h>
#include <opencv2/core.hpp>

namespace assist::opencv {

// Follow the green initial contour in a replay video and expose its image-plane points.
class OpenCVReplayContourTracker final : public core::SimpleTaskNode,
                                         public core::TaskInput_OnModification,
                                         public core::TaskInput_OnTaskValidation {
public:
    core::Params<core::Filename> p_seed;
    core::Params<unsigned> p_max_points;
    core::DataLinkIn<OpenCVImageData> d_image;
    core::DataLinkIn<image::CornersData> d_corners;
    core::DataOut<std::vector<Vec2d>> d_pixels;
    core::DataOut<std::vector<Vec3d>> d_positions;

    OpenCVReplayContourTracker();
    ~OpenCVReplayContourTracker() override;
    void on_modification(core::TaskEvent_Modification *) override { update(); }
    void on_validation(core::TaskEvent_TaskValidation *) override {}
    static const char * getDescription() { return "Track the initial green image contour through a video and map it to the display plane"; }

private:
    void update();
    bool initialize(const cv::Mat & frame);
    cv::Mat m_previous;
    std::vector<cv::Point2f> m_points;
    bool m_initialized = false;
    bool m_seed_error_reported = false;
    unsigned m_frames = 0;
    long m_last_image_modification = -1;
};

} // namespace assist::opencv
