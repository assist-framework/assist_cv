// Track optical flow between an experimental PNG reference and a recorded video.
// Migrated from the historical SOFA OpenCVPlugin components to native Assist tasks.
// Original input files are intentionally preserved; neither is bundled in assist_assets.
// The experiment requires these inputs to be restored for functional verification.

@plugins:
    assist_cv, assist_image
@assist:
    Clock : RTScheduler
        .ellapsed = 40

    Video : OpenCVVideoStreamer
        .Filename = /home/omar/projects/opencvplugin/scenes/TESTS/trackers/streamer1.avi
        .scheduler ~ Clock.signal

    Reference : OpenCVImageFileSource
        .filename = /home/omar/projects/opencvplugin/scenes/TESTS/trackers/viewer1.png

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
