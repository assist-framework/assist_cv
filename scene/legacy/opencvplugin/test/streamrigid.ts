// Native migration of the historical streamrigid.scn.
// Live chain: OptiTrack rigid-body poses + live camera image/resolution ->
// approximate default camera projection -> image-plane corners and overlay.
// The original scene's static magenta sphere is centered at
// (0.4, -0.3125, 1) with radius 0.1 and color (1, 0, 1, 1).
// The native status component preserves those parameters, but actual SOFA
// sphere rendering is not yet migrated; do not claim a complete GUI port.
// The original OpenCVModelViewComposite link used the historical `_view`
// spelling; the native TrackedCameraPose uses its typed rigid-body input.
// No camera recording, physical OptiTrack data or calibrated camera-to-marker
// transform accompanies this scene. Consequently no replacement pixels,
// pose or user-confirmed registration may be invented.
// For offline loading and stepping, deliberately leave Motive.signal and
// Camera.scheduler unconnected: network polling and camera capture must not
// start automatically. Connect both to Clock.signal for live acquisition.
// streamrigid.scn remains unchanged for comparison.

@plugins:
    assist_optitrack, assist_cv, assist_image

@assist:
    Clock : RTScheduler
        .ellapsed = 10

    TrackedRigids : vector<assist::core::Rigid<3,double>,std::allocator<assist::core::Rigid<3,double>>>

    Motive : ConnectToOptiTrack
        .scale = 1000
        .trackedRigidMarkers ~ TrackedRigids.value

    Camera : OpenCVCameraStreamer
        .cameraID = 0
        .autofocusOff = true

    ViewStatus : OpenCVLiveTrackedViewStatus
        .staticMarkerPosition = 0.4 -0.3125 1
        .staticMarkerRadius = 0.1
        .staticMarkerColor = 1 0 1 1
        .trackedRigids ~ TrackedRigids.value
        .cameraResolution ~ Camera.resolution
        .cameraImage ~ Camera.image

    CameraPose : TrackedCameraPose
        .markers ~ TrackedRigids.value
        .markerIndex = 0
        .intrinsicMatrix ~ ViewStatus.defaultIntrinsics
        .resolution ~ Camera.resolution
        .depth = 0.1

    ViewCamera : ProjectiveSceneCamera
        .projection ~ CameraPose.projectionMatrix
        .resolution ~ Camera.resolution
        .zNear = 0.001
        .zFar = 10

    Overlay : TextureRendering
        .inputImage ~ Camera.image
        .corners ~ CameraPose.corners
        .bgr = true
