// Apply a 5x5 Gaussian blur to a prerecorded OpenCV video.
// Display the filtered frames on a 2D texture plane.

@plugins:
    assist_cv, assist_image
@assist:
    // Use the shared OpenCV filter demonstration video from assist_assets.
    Clock : RTScheduler
        .ellapsed = 40

    Video : OpenCVVideoStreamer
        .Filename = Assets/OpenCV/filter-demo.mp4
        .scheduler ~ Clock.signal

    gauss : OpenCVGaussianFilter
        .in ~ Video.image
        .winsize = 5 5

    DisplayPlane : ImagePlaneCorners
        .center = 0 0 0
        .size = 1 1
        .orientation = 0 0 0 1

    FilteredImage : TextureRendering
        .inputImage ~ gauss.out
        .corners ~ DisplayPlane.corners
        .bgr = true
