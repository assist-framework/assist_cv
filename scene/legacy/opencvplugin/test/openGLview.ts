// Native migration of the original openGLview.scn.
// Historical workflow: live OptiTrack rigid poses -> model/view composition
// -> 800x600 display-plane corners and OpenGL camera placement. The original
// OpenCVCameraPositioner was explicitly disabled (activated=False), and the
// OpenCVViewer had no image input: no video stream is part of this experiment.
// Original tracked-marker position export used an absolute path on the
// experimenter's workstation. No recorded positions or tracked rigid-body
// poses accompany the scene, so no fabricated markers are written to disk.
// The original .scn remains unchanged to document the complete legacy scene.
// For interactive acquisition, explicitly connect Motive.signal to
// Clock.signal. The OptiTrack driver can then provide measured rigid poses;
// TrackedCameraPose computes a projection only when the requested marker
// exists. Its markerToCamera offset is identity because no calibration of
// that offset was saved. The 800x600 intrinsic matrix is the historical
// OpenCVDefaultModelMatrix approximation, not a calibrated physical camera.

@plugins:
    assist_optitrack, assist_cv, assist_image

@assist:
    Clock : RTScheduler
        .ellapsed = 10

    TrackedRigids : vector<assist::core::Rigid<3,double>,std::allocator<assist::core::Rigid<3,double>>>
    TrackedMarkers : vector<assist::core::Vec<3,double>,std::allocator<assist::core::Vec<3,double>>>

    Motive : ConnectToOptiTrack
        .scale = 1
        .trackedRigidMarkers ~ TrackedRigids.value
        .trackedMarkers ~ TrackedMarkers.value

    ViewStatus : OpenCVTrackedRigidViewStatus
        .width = 800
        .height = 600
        .trackedRigids ~ TrackedRigids.value

    CameraPose : TrackedCameraPose
        .markers ~ TrackedRigids.value
        .markerIndex = 0
        .intrinsicMatrix ~ ViewStatus.defaultIntrinsics
        .resolution ~ ViewStatus.resolution
        .depth = 0.1

    ViewCamera : ProjectiveSceneCamera
        .projection ~ CameraPose.projectionMatrix
        .resolution ~ ViewStatus.resolution
        .zNear = 0.001
        .zFar = 10
