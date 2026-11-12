// Preview frames from a live camera using native Assist OpenCV components.
// Scheduler-triggered acquisition feeds a textured image plane; a connected
// camera device is required for meaningful frame-output validation.

@plugins:
    assist_cv, assist_image
@assist:
    // Native replacement for the historical camera and image viewer.
    Clock : RTScheduler
        .ellapsed = 40

    Camera : OpenCVCameraStreamer
        .cameraID = 0
        .scheduler ~ Clock.signal

    // Screen-style unit quad; not calibrated world-space camera geometry.
    CameraPlane : ImagePlaneCorners
        .center = 0 0 0
        .size = 1 1
        .orientation = 0 0 0 1

    CameraView : TextureRendering
        .inputImage ~ Camera.image
        .corners ~ CameraPlane.corners
        // Camera's default colorSpaceConvert=4 converts BGR frames to RGB.
        .bgr = false
