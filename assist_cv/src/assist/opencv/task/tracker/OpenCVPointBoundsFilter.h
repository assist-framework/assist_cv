#pragma once

#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/core/type/Vec.h>

#include <vector>

namespace assist::opencv {

// Select image points in an axis-aligned pixel box, preserving contour order.
class OpenCVPointBoundsFilter final : public core::SimpleTaskNode,
                                      public core::TaskRequirement_Connected,
                                      public core::TaskInput_OnModification,
                                      public core::TaskInput_OnTaskValidation {
public:
    core::DataLinkIn<std::vector<Vec2d>> d_input;
    core::Params<Vec2d> p_min;
    core::Params<Vec2d> p_max;
    core::DataOut<std::vector<Vec2d>> d_output;

    OpenCVPointBoundsFilter();
    ~OpenCVPointBoundsFilter() override;

    void on_modification(core::TaskEvent_Modification*) override { execute(); }
    void on_validation(core::TaskEvent_TaskValidation*) override { execute(); }

    static const char* getDescription() {
        return "Select ordered 2D contour points inside an inclusive pixel bounding box";
    }

private:
    void execute();
};

} // namespace assist::opencv
