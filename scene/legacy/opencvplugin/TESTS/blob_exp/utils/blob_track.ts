// Native OpenCV migration of the historical prerecorded-video blob tracker.
// Preserve the active pipeline: Gaussian smoothing, 11-pixel convolution,
// thresholding, blob detection, preview, video export and five PNG exporters.
// The historical snap1/GrabCut stage was commented out and remains disabled.
// The original /home/omar/Videos/optflow/streamer1.avi is unavailable.
// The bundled video tests graph functionality, not experimental equivalence.
// Legacy convexity range 0.8 10 uses a maximum above OpenCV's valid [0,1]
// range; preserve the 0.8 minimum and cap the maximum at 1.0.

@plugins:
    assist_cv, assist_image
@assist:
    Clock : RTScheduler
        .ellapsed = 40

    Video : OpenCVVideoStreamer
        .Filename = Assets/OpenCV/filter-demo.mp4
        .scheduler ~ Clock.signal

    Snap0Raw : OpenCVPNGFileExport
        .filename = build/scene_migration/exports/blob_track/snap0
        .save = true
        .in ~ Video.image
        .scheduler ~ Clock.signal

    Blur : OpenCVGaussianFilter
        .in ~ Video.image
        .winsize = 5 5

    Snap2Blur : OpenCVPNGFileExport
        .filename = build/scene_migration/exports/blob_track/snap2
        .save = true
        .in ~ Blur.out
        .scheduler ~ Clock.signal

    Convolution : OpenCVFilter2D
        .in ~ Blur.out
        .kernelsize = 11

    Snap3Convolution : OpenCVPNGFileExport
        .filename = build/scene_migration/exports/blob_track/snap3
        .save = true
        .in ~ Convolution.out
        .scheduler ~ Clock.signal

    Threshold : OpenCVThresholdFilter
        .in ~ Convolution.out
        .value = 70

    Snap4Threshold : OpenCVPNGFileExport
        .filename = build/scene_migration/exports/blob_track/snap4
        .save = true
        .in ~ Threshold.out
        .scheduler ~ Clock.signal

    Blobs : OpenCVBlobImageFilter
        .in ~ Threshold.out
        .filterByArea = true
        .minArea = 40
        .maxArea = 60
        .minDistBetweenBlobs = 15
        .filterByConvexity = true
        .minConvexity = 0.8
        .maxConvexity = 1

    Snap5BlobDetection : OpenCVPNGFileExport
        .filename = build/scene_migration/exports/blob_track/snap5
        .save = true
        .in ~ Blobs.out
        .scheduler ~ Clock.signal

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
