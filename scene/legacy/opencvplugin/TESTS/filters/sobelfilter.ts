// Detect Sobel image gradients in a prerecorded OpenCV video.
// Display the edge image and export its frames as MP4 into build/.

@plugins:
    assist_cv, assist_image
@assist:
    Clock : RTScheduler
        .ellapsed = 40

    Video : OpenCVVideoStreamer
        .Filename = Assets/OpenCV/filter-demo.mp4
        .scheduler ~ Clock.signal

    sobel : OpenCVSobelFilter
        .in ~ Video.image

    SobelVideo : OpenCVVideoFileExport
        .filename = build/scene_migration/exports/sobel.mp4
        .save = true
        .in ~ sobel.out
        .scheduler ~ Clock.signal

    DisplayPlane : ImagePlaneCorners
        .center = 0 0 0
        .size = 1 1
        .orientation = 0 0 0 1

    FilteredImage : TextureRendering
        .inputImage ~ sobel.out
        .corners ~ DisplayPlane.corners
        .bgr = true
