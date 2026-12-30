// Stream an augmented-reality scene over TCP and publish tracked marker positions and rigid poses.
// Receive live OptiTrack measurements and expose marker and rigid-body data through
// the original network scene streamer on port 1234.

@plugins:
    assist_optitrack, assist_tcpip

@assist:
    Clock : RTScheduler
        .ellapsed = 25

    MarkersData : std::vector<assist::core::Vec<3,double>,std::allocator<assist::core::Vec<3,double>>>
    RigidsData : std::vector<assist::core::Rigid<3,double>,std::allocator<assist::core::Rigid<3,double>>>

    Motive : ConnectToOptiTrack
        .scale = 1000
        .trackedMarkers ~ MarkersData.value
        .trackedRigidMarkers ~ RigidsData.value
        .signal ~ Clock.signal

    SceneStream : TcpGeometrySceneStreamer
        .port = 1234
        .primary_name = optitrack
        .rigid_name = rigid
        .enable_network = true
        .positions ~ MarkersData.value
        .rigids ~ RigidsData.value
        .signal ~ Clock.signal
