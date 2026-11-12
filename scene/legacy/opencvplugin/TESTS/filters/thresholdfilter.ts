// Apply a to-zero threshold to the prerecorded demonstration video.
// Use a threshold of 110 to retain the brighter regions while suppressing
// darker regions, and display the result with the native image renderer.

@plugins:
    assist_cv, assist_image
@assist:
    // Use the shared OpenCV filter demonstration video from assist_assets.
    Clock : RTScheduler
        .ellapsed = 40

    Video : OpenCVVideoStreamer
        .Filename = Assets/OpenCV/filter-demo.mp4
        .scheduler ~ Clock.signal

    thresh : OpenCVThresholdFilter
        .in ~ Video.image
        .value = 110
        .threshold_type = 3

    DisplayPlane : ImagePlaneCorners
        .center = 0 0 0
        .size = 1 1
        .orientation = 0 0 0 1

    FilteredImage : TextureRendering
        .inputImage ~ thresh.out
        .corners ~ DisplayPlane.corners
        .bgr = true
