#pragma once

#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/core/type/Vec.h>

namespace assist::opencv {

// Historical first-point cluster rule, preserving the input contour order.
class OpenCVClusterTracker final : public core::SimpleTaskNode,
                                   public core::TaskRequirement_Connected,
                                   public core::TaskInput_OnModification,
                                   public core::TaskInput_OnTaskValidation {
public:
    core::DataLinkIn<std::vector<Vec2d>> d_input;
    core::Params<double> p_distance;
    core::DataOut<std::vector<Vec2d>> d_out;

    OpenCVClusterTracker();
    ~OpenCVClusterTracker() override;
    void on_modification(core::TaskEvent_Modification *) override { execute(); }
    void on_validation(core::TaskEvent_TaskValidation *) override { execute(); }
    void execute();

    static const char * getDescription() {
        return "Cluster nearby tracked contour pixels into representative centroids";
    }
};

} // namespace assist::opencv
