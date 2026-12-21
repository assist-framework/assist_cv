#pragma once

#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/core/type/Vec.h>
#include <assist/image/data/ImageData.h>

namespace assist::opencv {

// Pixel-order threshold tracker from the historical OpenCVPlugin.
class OpenCVThresholdTracker final : public core::SimpleTaskNode,
                                     public core::TaskRequirement_Connected,
                                     public core::TaskInput_OnModification,
                                     public core::TaskInput_OnTaskValidation {
public:
    core::DataLinkIn<image::BaseImageData> d_image;
    core::Params<int> p_value;
    core::Params<int> p_threshold_type;
    core::DataOut<std::vector<Vec2d>> d_out;

    OpenCVThresholdTracker();
    ~OpenCVThresholdTracker() override;
    void on_modification(core::TaskEvent_Modification *) override { execute(); }
    void on_validation(core::TaskEvent_TaskValidation *) override { execute(); }
    void execute();

    static const char * getDescription() {
        return "Track every nonzero pixel after the historical OpenCV threshold operation";
    }
};

} // namespace assist::opencv
