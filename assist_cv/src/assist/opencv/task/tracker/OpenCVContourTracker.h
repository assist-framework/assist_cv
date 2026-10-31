#pragma once

#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/image/data/ImageData.h>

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
