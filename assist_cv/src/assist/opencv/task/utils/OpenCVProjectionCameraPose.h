#pragma once

#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/image/data/ProjectionTypes.h>

namespace assist::opencv::utils {

// Reconstruct the rigid camera pose exposed by the historical
// OpenCVProjectiveStreamer.cameraPos data field. Keeping this explicit allows
// the SOFA ObjectHandler origin to remain connected after TS migration.
class OpenCVProjectionCameraPose final : public core::SimpleTaskNode,
                                         public core::TaskRequirement_Connected,
                                         public core::TaskInput_OnModification,
                                         public core::TaskInput_OnTaskValidation {
public:
    core::DataLinkIn<image::ProjectionMatrixData> d_projection;
    core::DataLinkOut<Rigid> d_cameraPose;

    OpenCVProjectionCameraPose();
    ~OpenCVProjectionCameraPose() override;

    void on_modification(core::TaskEvent_Modification *) override { execute(); }
    void on_validation(core::TaskEvent_TaskValidation *) override { execute(); }
    void execute();

    static const char * getDescription() {
        return "Recover the historical SOFA projective-streamer camera rigid pose from its 3x4 calibration";
    }
};

} // namespace assist::opencv::utils
