#pragma once

#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/image/data/ImageData.h>
#include <assist/core/type/Vec.h>

namespace assist::opencv {

// Extract selected intensity contours from a single-channel segmentation slice.
class OpenCVContourTracker final : public core::SimpleTaskNode,
                                   public core::TaskRequirement_Connected,
                                   public core::TaskInput_OnModification,
                                   public core::TaskInput_OnTaskValidation {
public:
    core::DataLinkIn<image::BaseImageData> d_image;
    core::Params<int> p_min;
    core::Params<int> p_max;
    // Color ranges use RGB order, even though OpenCV stores the input in BGR.
    // The original monochrome threshold remains unchanged.
    core::Params<Vec3i> p_rgb_min;
    core::Params<Vec3i> p_rgb_max;
    core::Params<bool> p_grayscale;
    core::Params<int> p_contour;
    core::DataOut<std::vector<Vec2d>> d_out;

    OpenCVContourTracker();
    ~OpenCVContourTracker() override;
    void on_modification(core::TaskEvent_Modification *) override { execute(); }
    void on_validation(core::TaskEvent_TaskValidation *) override { execute(); }
    void execute();

    static const char * getDescription() {
        return "Extract 2D contours in an intensity interval from a segmentation image";
    }
};

} // namespace assist::opencv
