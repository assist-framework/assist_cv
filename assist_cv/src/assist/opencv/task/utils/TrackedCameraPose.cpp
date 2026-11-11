#include <assist/opencv/task/utils/TrackedCameraPose.h>
#include <assist/core/ObjectFactory.h>

namespace assist::opencv::utils {

TrackedCameraPose::TrackedCameraPose()
    : d_markers(_init("markers", "Tracked rigid-body poses available for camera attachment"))
    , d_markerIndex(_init(0u, "markerIndex", "Index of the tracked rigid body carrying the camera"))
    , d_markerToCamera(_init(Rigid(Vec3d(0,0,0), Quat(0,0,0,1)), "markerToCamera", "Calibrated camera offset from the marker"))
    , d_intrinsic(_init("intrinsicMatrix", "Camera intrinsic matrix"))
    , d_resolution(_init("resolution", "Image width and height in pixels for projection corners"))
    , d_depth(_init(0.1, "depth", "Distance from the camera to the displayed image plane"))
    , d_cameraPose(_init("cameraPose", "Camera extrinsic pose"))
    , d_hasTrackedMarker(_init(false, "hasTrackedMarker", "Requested tracked marker actually exists"))
    , d_projection(_init("projectionMatrix", "Calibrated camera projection"))
    , d_corners(_init("corners", "World-space image corners")) {
    addInputModification({&d_markers, &d_markerIndex, &d_markerToCamera, &d_intrinsic, &d_resolution, &d_depth});
}

TrackedCameraPose::~TrackedCameraPose() {
    auto& policy = get_modification_policy();
    policy.delInput(&d_markers);
    policy.delInput(&d_markerIndex);
    policy.delInput(&d_markerToCamera);
    policy.delInput(&d_intrinsic);
    policy.delInput(&d_resolution);
    policy.delInput(&d_depth);
}

void TrackedCameraPose::on_modification(core::TaskEvent_Modification *) { update(); }
void TrackedCameraPose::on_validation(core::TaskEvent_TaskValidation *) { update(); }

void TrackedCameraPose::update() {
    Rigid pose = d_markerToCamera.getValue();
    if (d_markers.isConnected()) {
        const auto & markers = d_markers.getValue();
        const bool valid = d_markerIndex.getValue() < markers.size();
        d_hasTrackedMarker.setValue(valid);
        // A connected but empty tracking input represents missing physical
        // measurements, not a valid identity pose. Do not publish a new
        // projection or view-plane corners in that case.
        if (!valid) return;
        pose = markers[d_markerIndex.getValue()] * pose;
    } else {
        // Preserve the existing untracked/manual-camera mode for callers
        // providing a fixed markerToCamera transform without tracking links.
        d_hasTrackedMarker.setValue(false);
    }
    d_cameraPose.setValue(pose);
    if (!d_intrinsic.isConnected() || !d_resolution.isConnected()) return;
    const auto projection = image::ProjectionMatrixData(d_intrinsic.getValue(), pose);
    d_projection.setValue(projection);
    const auto resolution = d_resolution.getValue();
    const auto depth = d_depth.getValue();
    const Vec3d origin = projection.get3DFrom2DPosition(0, 0, depth);
    const Vec3d x = projection.get3DFrom2DPosition(resolution[0], 0, depth) - origin;
    const Vec3d y = projection.get3DFrom2DPosition(0, resolution[1], depth) - origin;
    d_corners.setValue(image::CornersData(origin, x, y));
}

int TrackedCameraPoseClass = core::ObjectFactory::RegisterObject()
    .add<TrackedCameraPose>();

}
