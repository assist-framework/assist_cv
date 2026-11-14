// Detect circular image features in recorded video using the native OpenCV pipeline.
// Gaussian smoothing, convolution, thresholding and Hough circle detection feed
// both a texture preview and a video exporter. The original IMG_9976.MOV is
// unavailable; use the portable, shared demo recording for load/graph tests.
// Results from that recording are not a substitute for historical tracking
// measurements, which require the original experimental video.

@plugins:
    assist_cv, assist_image
@assist:
    // Real native image and feature pipeline corresponding to legacy hough_track.
    Clock : RTScheduler
        .ellapsed = 40

    Video : OpenCVVideoStreamer
        .Filename = Assets/OpenCV/filter-demo.mp4
        .scheduler ~ Clock.signal

    conv0 : OpenCVGaussianFilter
        .in ~ Video.image
        .winsize = 5 5

    gauss0 : OpenCVFilter2D
        .in ~ conv0.out
        .kernelsize = 23

    ft : OpenCVThresholdFilter
        .in ~ gauss0.out
        .value = 70

    hough : OpenCVHoughCircleImageFilter
        .in ~ ft.out
        .distpoint = 1
        .cany = 200
        .center = 100
        .minradius = 1
        .maxradius = 10

    CircleVideo : OpenCVVideoFileExport
        .filename = ./markers.mov
        .in ~ hough.out
        .scheduler ~ Clock.signal

    DisplayPlane : ImagePlaneCorners
        .center = 0 0 0
        .size = 1 1
        .orientation = 0 0 0 1

    CircleImage : TextureRendering
        .inputImage ~ hough.out
        .corners ~ DisplayPlane.corners
        .bgr = true
