// Track optical flow between a reference PNG and a recorded video.
// Migrated from historical SOFA OpenCVPlugin components to native Assist tasks.
// The original experiment's streamer1.avi and viewer1.png are unavailable.
// Reuse the bundled synthetic demonstration video and its first-frame image.
// This validates the native graph without reproducing historical measurements.

@plugins:
    assist_cv, assist_image
@assist:
    Clock : RTScheduler
        .ellapsed = 40

    Video : OpenCVVideoStreamer
        .Filename = Assets/OpenCV/filter-demo.mp4
        .scheduler ~ Clock.signal

    Reference : OpenCVImageFileSource
        .filename = Assets/OpenCV/filter-demo-first-frame.png

    ReferenceColor : OpenCVColorFilter
        .in ~ Reference.image
        .color_min = 0 45 0
        .color_max = 80 255 0
        .changeInside = false
        .colorInside = 0 255 0 255
        .changeOutside = true

    CurrentColor : OpenCVColorFilter
        .in ~ Video.image
        .color_min = 0 45 0
        .color_max = 80 255 0
        .changeInside = false
        .colorInside = 0 255 0 255
        .changeOutside = true

    Contours : OpenCVContourTracker
        .image ~ ReferenceColor.out

    Clusters : OpenCVClusterTracker
        .input ~ Contours.out
        .distpoint = 10

    // The tracker writes its annotated frame through a DataLinkOut.
    // Give that output a native writable OpenCVImageData destination instead
    // of incorrectly connecting an output link directly to a renderer input.
    TrackedOverlay : OpenCVImageData

    OpticalFlow : OpenCVOpticalFlowTracker
        .imagePrev ~ ReferenceColor.out
        .imageCurr ~ CurrentColor.out
        .in ~ Clusters.out
        .outImage ~ TrackedOverlay.value
        .winsize = 16 16
        .iter = 30
        .level = 10
        .draw_pts = true

    DisplayPlane : ImagePlaneCorners
        .center = 0 0 0
        .size = 1 1
        .orientation = 0 0 0 1

    // Preview the actual image annotated by the optical-flow tracker.
    // Historical tracking parameters and point-flow links remain intact.
    TrackedFramePreview : TextureRendering
        .inputImage ~ TrackedOverlay.value
        .corners ~ DisplayPlane.corners
        .bgr = true
