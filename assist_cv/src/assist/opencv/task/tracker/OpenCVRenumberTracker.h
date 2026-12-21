#pragma once

#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/core/type/Vec.h>

namespace assist::opencv {

// Historical nearest-neighbour ordering of an unordered pixel contour.
class OpenCVRenumberTracker final : public core::SimpleTaskNode,
                                    public core::TaskRequirement_Connected,
                                    public core::TaskInput_OnModification,
                                    public core::TaskInput_OnTaskValidation {
public:
    core::DataLinkIn<std::vector<Vec2d>> d_input;
    // Historical scenes connect this to a second tracker: its first point is
    // the initial seed. The zero vector remains the default without a seed.
    core::DataLinkIn<std::vector<Vec2d>> d_init;
    core::DataOut<std::vector<Vec2d>> d_out;

    OpenCVRenumberTracker();
    ~OpenCVRenumberTracker() override;
    void on_modification(core::TaskEvent_Modification *) override { execute(); }
    void on_validation(core::TaskEvent_TaskValidation *) override { execute(); }
    void execute();

    static const char * getDescription() {
        return "Order tracked pixels from an initial seed by nearest neighbour";
    }
};

} // namespace assist::opencv
