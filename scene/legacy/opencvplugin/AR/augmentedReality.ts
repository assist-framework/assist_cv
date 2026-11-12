// Overlay a tracked camera image using native ASSIST OpenCV and OptiTrack components.
@plugins:
    assist_cv, assist_image, assist_optitrack
@assist:
    // Deterministic camera input for headless tests. Replace Video with an
    // OpenCVCameraStreamer to use a live camera without changing the graph.
    Clock : RTScheduler
        .ellapsed = 40

    Video : OpenCVVideoStreamer
        .Filename = Assets/OpenCV/filter-demo.mp4
        .scheduler ~ Clock.signal

    OptiTrack : ConnectToOptiTrack
        .scale = 1000
        .signal ~ Clock.signal
        .trackedRigidMarkers ~ TrackedRigids.value

    // The original scene used marker-to-camera calibration through
    // OpenCVPoseToRigidWrapper and RegCstMultRigid. The last four values are
    // the quaternion converted from its Rodrigues rotation vector.
    TrackedRigids : vector<assist::core::Rigid<3,double>,std::allocator<assist::core::Rigid<3,double>>>

    CameraPose : TrackedCameraPose
        .markers ~ TrackedRigids.value
        .markerIndex = 0
        .markerToCamera = 0.262376 0.379077 -3.08653 -0.00337956571007109 0.0477368274884638 -0.119832447618251 0.991640034657116
        .intrinsicMatrix ~ CameraK.value
        .resolution ~ Video.resolution
        .depth = 0.1

    CameraK : IntrinsicMatrixData
        .value = 1137.1533 0 635.07 1132.447 383.2743

    CameraImage : TextureRendering
        .inputImage ~ Video.image
        .corners ~ CameraPose.corners
        .bgr = true
