#include <assist/opencv/task/utils/ProjectiveContourImageOverlay.h>
#include <assist/core/ObjectFactory.h>

#include <cmath>
#include <vector>

namespace assist::opencv {

ProjectiveContourImageOverlay::ProjectiveContourImageOverlay()
    : l_positions(_init("positions", "Existing 3D contour vertex positions"))
    , l_edges(_init("edges", "Existing 3D contour edges"))
    , l_projection(_init("projection", "Projection calibrated for the video image"))
    , l_corners(_init("corners", "World-space video image corners"))
    , l_resolution(_init("resolution", "Video image resolution in pixels"))
    , d_positions(_init(std::vector<Vec3d>{}, "projected_positions", "Contour vertices on the image plane"))
    , d_edges(_init(std::vector<Vec2u>{}, "projected_edges", "Valid edges in the projected contour"))
{
    addInputModification({&l_positions, &l_edges, &l_projection, &l_corners, &l_resolution});
}

ProjectiveContourImageOverlay::~ProjectiveContourImageOverlay() {
    auto& policy = get_modification_policy();
    policy.delInput(&l_positions);
    policy.delInput(&l_edges);
    policy.delInput(&l_projection);
    policy.delInput(&l_corners);
    policy.delInput(&l_resolution);
}

void ProjectiveContourImageOverlay::update() {
    auto& positions = d_positions.beginEdit();
    auto& edges = d_edges.beginEdit();
    positions.clear();
    edges.clear();

    if (l_positions.isConnected() && l_edges.isConnected() &&
        l_projection.isConnected() && l_corners.isConnected() &&
        l_resolution.isConnected()) {
        const auto resolution = l_resolution.getValue();
        if (resolution[0] != 0 && resolution[1] != 0) {
            const auto& source = l_positions.getValue();
            const auto& connectivity = l_edges.getValue();
            const auto& projection = l_projection.getValue();
            const auto& corners = l_corners.getValue();
            const double width = double(resolution[0]);
            const double height = double(resolution[1]);

            // Keep the original vertex indices: the previously computed edge
            // connectivity is passed through without reconstructing contours.
            positions.resize(source.size(), Vec3d(0., 0., 0.));
            std::vector<unsigned char> valid(source.size(), 0);
            for (std::size_t i = 0; i < source.size(); ++i) {
                const Vec2d pixel = projection.get2DFrom3DPosition(source[i]);
                if (!std::isfinite(pixel[0]) || !std::isfinite(pixel[1]))
                    continue;
                const Vec3d point = corners.getP00() +
                    corners.getX() * (pixel[0] / width) +
                    corners.getY() * (pixel[1] / height);
                if (!std::isfinite(point[0]) || !std::isfinite(point[1]) ||
                    !std::isfinite(point[2]))
                    continue;
                positions[i] = point;
                valid[i] = 1;
            }
            edges.reserve(connectivity.size());
            for (const auto& edge : connectivity) {
                if (edge[0] < valid.size() && edge[1] < valid.size() &&
                    valid[edge[0]] && valid[edge[1]])
                    edges.push_back(edge);
            }
        }
    }
    d_edges.endEdit();
    d_positions.endEdit();
}

static int ProjectiveContourImageOverlayClass =
    core::ObjectFactory::RegisterObject().add<ProjectiveContourImageOverlay>();

} // namespace assist::opencv
