// Detect circular image features in recorded video using the native OpenCV pipeline.
// Gaussian smoothing, convolution, thresholding and Hough circle detection feed
// both a texture preview and a video exporter. The original recording is required
// to verify the historical tracking results and is currently unavailable.

@plugins:
    assist_cv, assist_image
@assist:
    // Real native image and feature pipeline corresponding to legacy hough_track.
    Clock : RTScheduler
        .ellapsed = 40

    Video : OpenCVVideoStreamer
        .Filename = /home/omar/projects/opencvplugin/scenes/TESTS/blob_exp/IMG_9976.MOV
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
