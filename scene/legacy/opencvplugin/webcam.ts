// Capture a camera frame and apply a native ASSIST Canny edge filter.
@plugins:
    assist_cv
@assist:
    // Open Camera.image or Canny.out with the OpenCV image data widget.
    Clock : RTScheduler
        .ellapsed = 40

    Camera : OpenCVCameraStreamer
        .cameraID = 0
        .scheduler ~ Clock.signal

    Canny : OpenCVCannyFilter
        .in ~ Camera.image
