// Native migration of the historical biological-marker optical-flow scene.
// The original /home/omar recording is unavailable. This reproducible demo
// uses a video and separate first-frame reference stored in assist_assets.
// The original .scn DOES contain an explicit 3x4 projection matrix. Preserve
// its coefficients in the native projective camera, but do not imply that the
// independent demonstration video was acquired with that calibrated camera.
// The 2D-to-3D conversion still uses an uncalibrated image transform: it must
// not be interpreted as the original experiment's reconstructed 3D geometry.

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

    // Original OpenCVProjectiveViewer.projectionMatrix from bioMarker_tracking.scn.
    // Preserve the historical numerical camera coefficients and near/far
    // clipping independently of the substituted video and 3D transform.
    HistoricalProjectiveCamera : ProjectiveSceneCamera
        .projectionAtLoad = -564.503 -412.022 153.539 357.49 -56.4545 -330.925 -595.4 271.677 0.178964 -0.976198 0.122514 0.846253
        .resolution ~ Video.resolution
        .zNear = 0.001
        .zFar = 100

    // No original measured correspondence between the demo image and camera
    // has been established. Keep this conversion explicitly uncalibrated.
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
