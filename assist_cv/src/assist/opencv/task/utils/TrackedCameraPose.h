#pragma once

#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/core/model/tasks/TaskRequirements.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/image/data/ProjectionTypes.h>

namespace assist::opencv::utils {

class TrackedCameraPose : public core::SimpleTaskNode
                        , public core::TaskInput_OnModification
                        , public core::TaskInput_OnTaskValidation {
public:
    static const char* getDescription() {
        return "Compute a calibrated camera pose, projection and display plane from a tracked rigid marker.";
    }

    core::DataLinkIn<std::vector<Rigid>> d_markers;
    core::Params<unsigned> d_markerIndex;
    core::Params<Rigid> d_markerToCamera;
    core::DataLinkIn<image::IntrinsicMatrixData> d_intrinsic;
    core::DataLinkIn<Vec2u> d_resolution;
    core::Params<double> d_depth;
    core::DataOut<Rigid> d_cameraPose;
    // True only when the requested marker index exists in the live input.
    // In particular, an absent OptiTrack observation must not be interpreted
    // as an identity camera pose or a successful external registration.
    core::DataOut<bool> d_hasTrackedMarker;
    core::DataOut<image::ProjectionMatrixData> d_projection;
    core::DataOut<image::CornersData> d_corners;

    TrackedCameraPose();
    ~TrackedCameraPose() override;

protected:
    void on_modification(core::TaskEvent_Modification *) override;
    void on_validation(core::TaskEvent_TaskValidation *) override;

private:
    void update();
};

}
