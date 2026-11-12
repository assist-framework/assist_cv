// Stream an augmented-reality scene over TCP and publish tracked marker positions and rigid poses.
// Receive live OptiTrack measurements and expose marker and rigid-body data through
// the original network scene streamer on port 1234.

@plugins:
    assist_optitrack

@assist:
    Clock : RTScheduler
        .ellapsed = 25

    MarkersData : vector<assist::core::Vec<3,double>,std::allocator<assist::core::Vec<3,double>>>
    RigidsData : vector<assist::core::Rigid<3,double>,std::allocator<assist::core::Rigid<3,double>>>

    Motive : ConnectToOptiTrack
        .scale = 1000
        .trackedMarkers ~ MarkersData.value
        .trackedRigidMarkers ~ RigidsData.value
        .signal ~ Clock.signal

    SceneStream : OptiTrackSceneStreamer
        .port = 1234
        .trackedMarkers ~ MarkersData.value
        .trackedRigidMarkers ~ RigidsData.value
        .signal ~ Clock.signal
