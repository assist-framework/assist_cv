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

    OpticalFlow : OpenCVOpticalFlowTracker
        .imagePrev ~ ReferenceColor.out
        .imageCurr ~ CurrentColor.out
        .in ~ Clusters.out
        .winsize = 16 16
        .iter = 30
        .level = 10

    DisplayPlane : ImagePlaneCorners
        .center = 0 0 0
        .size = 1 1
        .orientation = 0 0 0 1

    // Preview the filtered current frame through its compatible DataOut.
    // OpticalFlow.outImage is a DataLinkOut and cannot directly feed
    // TextureRendering.inputImage; its tracking-overlay visualization
    // requires an explicit compatible output adapter.
    CurrentFramePreview : TextureRendering
        .inputImage ~ CurrentColor.out
        .corners ~ DisplayPlane.corners
        .bgr = true
