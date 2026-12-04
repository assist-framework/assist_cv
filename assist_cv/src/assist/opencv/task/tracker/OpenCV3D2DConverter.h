#pragma once

#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/core/model/tasks/TaskRequirements.h>
#include <assist/image/data/ProjectionTypes.h>

namespace assist::opencv {

// Native counterpart of the historical OpenCV3D2DConverter. Keep the
// ProjectionMatrixData projection formula shared with the legacy component.
class OpenCV3D2DConverter final : public core::SimpleTaskNode,
                                   public core::TaskRequirement_Connected,
                                   public core::TaskInput_OnModification,
                                   public core::TaskInput_OnTaskValidation {
public:
    core::DataLinkIn<std::vector<Vec3d>> d_input;
    core::Params<std::vector<Vec3d>> p_points;
    core::DataLinkIn<image::ProjectionMatrixData> d_projectionMatrix;
    core::DataLinkOut<std::vector<Vec2d>> d_output;

    OpenCV3D2DConverter();
    ~OpenCV3D2DConverter() override;

    static const char *getDescription() {
        return "Project 3D points into camera pixels using a projection matrix";
    }

protected:
    void on_modification(core::TaskEvent_Modification *) override { execute(); }
    void on_validation(core::TaskEvent_TaskValidation *) override { execute(); }

private:
    void execute();
};

// Integer-pixel transport is a separate, explicit stage: subpixel positions
// remain available to numerical consumers of OpenCV3D2DConverter.
class OpenCVPixelQuantizer final : public core::SimpleTaskNode,
                                   public core::TaskRequirement_Connected,
                                   public core::TaskInput_OnModification,
                                   public core::TaskInput_OnTaskValidation {
public:
    core::DataLinkIn<std::vector<Vec2d>> d_input;
    core::DataLinkOut<std::vector<Vec2i>> d_output;

    OpenCVPixelQuantizer();
    ~OpenCVPixelQuantizer() override;

    static const char *getDescription() {
        return "Round subpixel coordinates to integer pixels for image/ROS transport";
    }

protected:
    void on_modification(core::TaskEvent_Modification *) override { execute(); }
    void on_validation(core::TaskEvent_TaskValidation *) override { execute(); }

private:
    void execute();
};

} // namespace assist::opencv
