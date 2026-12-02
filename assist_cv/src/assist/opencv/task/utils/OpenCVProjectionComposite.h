#pragma once

#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/core/model/tasks/TaskRequirements.h>
#include <assist/image/data/ProjectionTypes.h>

namespace assist::opencv::utils {

// Native counterpart of the historical SOFA projection-composite component.
// ProjectionMatrixData owns the exact intrinsic/extrinsic composition formula.
class OpenCVProjectionComposite : public core::SimpleTaskNode
                                , public core::TaskInput_OnModification
                                , public core::TaskInput_OnTaskValidation {
public:
    static const char* getDescription() {
        return "Compose a camera projection from intrinsic calibration and an extrinsic rigid pose.";
    }

    core::Params<image::IntrinsicMatrixData> d_intrinsicMatrix;
    core::Params<image::ExtrinsicMatrixData> d_extrinsicMatrix;
    core::DataLinkIn<image::ExtrinsicMatrixData> l_extrinsicInput;
    core::DataLinkOut<image::ProjectionMatrixData> d_projectionMatrix;

    OpenCVProjectionComposite();
    ~OpenCVProjectionComposite() override;

protected:
    void on_modification(core::TaskEvent_Modification*) override;
    void on_validation(core::TaskEvent_TaskValidation*) override;

private:
    void update();
};

} // namespace assist::opencv::utils
