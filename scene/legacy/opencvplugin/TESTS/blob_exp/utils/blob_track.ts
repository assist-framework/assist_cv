// Native OpenCV migration of the historical prerecorded-video blob tracker.
// Preserve the active pipeline: Gaussian smoothing, 11-pixel convolution,
// thresholding, blob detection, preview, and video export.
// GrabCut was disabled in the historical scene and remains disabled here.
// The original /home/omar/Videos/optflow/streamer1.avi is unavailable.
// Use the repository's shared test video for a reproducible native pipeline.
// Historical intermediate PNG exporters require a separate native adapter.

@plugins:
    assist_cv, assist_image
@assist:
    Clock : RTScheduler
        .ellapsed = 40

    Video : OpenCVVideoStreamer
        .Filename = Assets/OpenCV/filter-demo.mp4
        .scheduler ~ Clock.signal

    Blur : OpenCVGaussianFilter
        .in ~ Video.image
        .winsize = 5 5

    Convolution : OpenCVFilter2D
        .in ~ Blur.out
        .kernelsize = 11

    Threshold : OpenCVThresholdFilter
        .in ~ Convolution.out
        .value = 70

    Blobs : OpenCVBlobImageFilter
        .in ~ Threshold.out
        .filterByArea = true
        .minArea = 40
        .maxArea = 60
        .minDistBetweenBlobs = 15
        .filterByConvexity = true
        .minConvexity = 0.08
        .maxConvexity = 1

    BlobVideo : OpenCVVideoFileExport
        .filename = ./markers.mov
        .in ~ Blobs.out
        .scheduler ~ Clock.signal

    DisplayPlane : ImagePlaneCorners
        .center = 0 0 0
        .size = 1 1
        .orientation = 0 0 0 1

    BlobImage : TextureRendering
        .inputImage ~ Blobs.out
        .corners ~ DisplayPlane.corners
        .bgr = true
