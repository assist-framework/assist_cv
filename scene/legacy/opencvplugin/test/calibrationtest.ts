// Native migration of the historical live OptiTrack/TCP calibration scene.
// The ten original 3D reference markers are preserved in their original units.
// The historical .scn remains intact for reference and comparison.
// No synchronized live OptiTrack capture, selected marker correspondences,
// or user click events were recorded in the experimental scene.
// The tracking component and legacy-compatible TCP streamer are intentionally
// disconnected from Clock.signal for offline regression tests: neither a UDP
// receiver nor a TCP listener is started when the scene is loaded or stepped.
// For live use, connect Motive.signal and SceneStream.signal to Clock.signal.
// Interactive PCA correspondence identification and user-confirmed capture
// must also be implemented and validated before exposing a registration pose.

@plugins:
    assist_optitrack, assist_cv, assist_tcpip
@assist:
    Clock : RTScheduler
        .ellapsed = 25

    MarkersData : std::vector<assist::core::Vec<3,double>,std::allocator<assist::core::Vec<3,double>>>
    RigidsData : std::vector<assist::core::Rigid<3,double>,std::allocator<assist::core::Rigid<3,double>>>

    Motive : ConnectToOptiTrack
        .dataPort = 1511
        .scale = 1000
        .trackedMarkers ~ MarkersData.value
        .trackedRigidMarkers ~ RigidsData.value

    CalibrationReference : OpenCVOptiTrackCalibrationReference
        .referenceMarkers = -86.7316 204.694 81.5849 -57.1196 83.6372 103.787 -3.96708 131.241 101.978 37.1884 68.4936 120.642 69.3238 101.73 123.81 15.0119 149.141 151.079 53.4754 108.415 170.392 11.7093 47.566 177.252 -32.2813 91.9752 160.439 -52.6038 130.279 181.211
        .trackedMarkers ~ MarkersData.value

    SceneStream : TcpGeometrySceneStreamer
        .port = 1234
        .primary_name = optitrack
        .rigid_name = rigid
        .enable_network = true
        .positions ~ MarkersData.value
        .rigids ~ RigidsData.value
