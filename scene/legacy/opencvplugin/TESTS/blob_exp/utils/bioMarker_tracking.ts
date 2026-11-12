// Native migration of the historical biological-marker optical-flow scene.
// The original /home/omar recording and projective-camera calibration are
// unavailable. This reproducible functional demo uses a video and a separate
// first-frame reference stored exclusively in assist_assets.
// The 2D-to-3D conversion uses a default image coordinate transform and must
// not be interpreted as the original experiment's calibrated 3D geometry.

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

    // Apply the same colour selection to the fixed image and video frames.
    ReferenceColor : OpenCVColorFilter
        .in ~ Reference.image
        .color_min = 0 45 0
        .color_max = 80 255 0
        .changeInside = false
        .changeOutside = true

    CurrentColor : OpenCVColorFilter
        .in ~ Video.image
        .color_min = 0 45 0
        .color_max = 80 255 0
        .changeInside = false
        .changeOutside = true

    ReferenceContours : OpenCVContourTracker
        .image ~ ReferenceColor.out

    ReferenceMarkers : OpenCVClusterTracker
        .input ~ ReferenceContours.out
        .distpoint = 10

    MarkerOpticalFlow : OpenCVOpticalFlowTracker
        .imagePrev ~ ReferenceColor.out
        .imageCurr ~ CurrentColor.out
        .in ~ ReferenceMarkers.out
        .winsize = 16 16
        .iter = 30
        .level = 3
        .draw_pts = true

    // The historical projector calibration is not bundled with this scene.
    // This keeps the conversion stage wired without fabricating patient poses.
    ImageCoordinates : ImageTransform
    MarkerPositions3D : OpenCV2D3DConverter
        .input ~ MarkerOpticalFlow.trackedPoints
        .transform ~ ImageCoordinates

    DisplayPlane : ImagePlaneCorners
        .center = 0 0 0
        .size = 1 1
        .orientation = 0 0 0 1

    CurrentVideoPreview : TextureRendering
        .inputImage ~ CurrentColor.out
        .corners ~ DisplayPlane.corners
        .bgr = true
