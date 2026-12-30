// Native live hand-eye calibration graph. The original acquisition sources
// remain live: OptiTrack rigid bodies and camera ArUco/ChArUco observations.
// Calibration is exposed through the current ComputeTransformation parameters
// so acquisition can still be controlled interactively without SOFA callbacks.

@plugins:
    assist_cv, assist_optitrack
@assist:
    MarkerRotation : vector<double,std::allocator<double>>
    MarkerTranslation : vector<double,std::allocator<double>>
    DetectedCorners : int
    TrackedRigids : vector<assist::core::Rigid<3,double>,std::allocator<assist::core::Rigid<3,double>>>
    HandEyeMatrix : std::vector<std::vector<double, std::allocator<double> >, std::allocator<std::vector<double, std::allocator<double> > >>

    AcquisitionClock : RTScheduler
        .ellapsed = 10

    Camera : OpenCVCameraStreamer
        .cameraID = -1
        .scheduler ~ AcquisitionClock.signal

    OptiTrack : ConnectToOptiTrack
        .signal ~ AcquisitionClock.signal
        .trackedRigidMarkers ~ TrackedRigids.value

    MarkerDetector : ArucoDetection
        .inputImage ~ Camera.image
        .drawMarkers = true
        .rotationBoard ~ MarkerRotation.value
        .translationBoard ~ MarkerTranslation.value
        .numberOfDetectedCorners ~ DetectedCorners.value

    HandEyeCalibration : ComputeTransformation
        .rotationBase ~ MarkerRotation.value
        .translationBase ~ MarkerTranslation.value
        .numberOfDetectedCorners ~ DetectedCorners.value
        .poseTarget ~ TrackedRigids.value
        .transformationMatrix ~ HandEyeMatrix.value
        .computeTransfo = true
        .capturePosition = false
        .computeHandEye = false

