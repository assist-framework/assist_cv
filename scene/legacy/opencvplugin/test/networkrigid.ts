// Native migration of the historical networkrigid.scn.
// Original live chain: TCP SceneReceiver at 127.0.0.1:1234 -> remotely
// tracked 3D markers and rigid poses -> user-confirmed 3D/2D capture
// synchronized with a physical camera -> chessboard intrinsics -> PnP ->
// relative rigid composition, projection and camera overlay.
// No synchronized network frames, camera captures, 2D selections or matching
// chessboard calibration images are stored with this experiment.
// The historical .scn remains available unchanged for comparison.
// OptiTrackSceneReceiver is the native counterpart of the original framed
// TCP NetworkPlugin protocol, NOT the unrelated TCPIPClient image stream.
// The receiver and physical camera are deliberately not scheduler-driven
// during offline regression: neither hardware access nor network connection
// must occur when loading the graph or advancing two simulation steps.
// For actual live use, explicitly wire Receiver.signal and Camera.scheduler
// to Clock.signal and provide verified correspondences and camera intrinsics
// before enabling PnP, model-view transforms or camera-pose publishing.

@plugins:
    assist_optitrack, assist_cv, assist_tcpip
@assist:
    Clock : RTScheduler
        .ellapsed = 50

    MarkersData : vector<assist::core::Vec<3,double>,std::allocator<assist::core::Vec<3,double>>>
    RigidsData : vector<assist::core::Rigid<3,double>,std::allocator<assist::core::Rigid<3,double>>>

    Receiver : OptiTrackSceneReceiver
        .host = 127.0.0.1
        .port = 1234
        .trackedMarkers ~ MarkersData.value
        .trackedRigidMarkers ~ RigidsData.value

    Camera : OpenCVCameraStreamer
        .cameraID = 0

    CalibrationStatus : OpenCVNetworkRigidCalibrationStatus
        .historicalCalibrationDirectory = chessboardWebcam
        .remoteMarkers ~ MarkersData.value
        .remoteRigids ~ RigidsData.value
        .cameraImage ~ Camera.image
