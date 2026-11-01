#pragma once

#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/core/model/tasks/TaskRequirements.h>
#include <assist/image/data/ProjectionTypes.h>

#include <vector>

namespace assist::opencv {

// Presentation-only adapter: reuses the already computed 3D silhouette edges
// and projects them onto the same world-space image plane as TextureRendering.
// No proximity, constraint direction or silhouette is computed here.
class ProjectiveContourImageOverlay final : public core::SimpleTaskNode,
                                            public core::TaskInput_OnModification,
                                            public core::TaskInput_OnTaskValidation {
public:
    core::DataLinkIn<std::vector<Vec3d>> l_positions;
    core::DataLinkIn<std::vector<Vec2u>> l_edges;
    core::DataLinkIn<image::ProjectionMatrixData> l_projection;
    core::DataLinkIn<image::CornersData> l_corners;
    core::DataLinkIn<Vec2u> l_resolution;

    core::DataOut<std::vector<Vec3d>> d_positions;
    core::DataOut<std::vector<Vec2u>> d_edges;

    ProjectiveContourImageOverlay();
    ~ProjectiveContourImageOverlay() override;

    static const char* getDescription() {
        return "Place previously computed projective silhouette edges on the video image plane";
    }

    void on_modification(core::TaskEvent_Modification*) override { update(); }
    void on_validation(core::TaskEvent_TaskValidation*) override { update(); }

private:
    void update();
};

} // namespace assist::opencv
