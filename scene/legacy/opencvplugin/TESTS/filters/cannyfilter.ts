// Detect Canny edges in a prerecorded OpenCV video.
// Display the processed frames and export the results as MP4 and PNG into build/.

@plugins:
    assist_cv, assist_image
@assist:
    Clock : RTScheduler
        .ellapsed = 40

    Video : OpenCVVideoStreamer
        .Filename = Assets/OpenCV/filter-demo.mp4
        .scheduler ~ Clock.signal

    canny : OpenCVCannyFilter
        .in ~ Video.image

    CannyVideo : OpenCVVideoFileExport
        .filename = build/scene_migration/exports/canny.mp4
        .in ~ canny.out
        .scheduler ~ Clock.signal

    CannyPNGs : OpenCVPNGFileExport
        .filename = build/scene_migration/exports/canny
        .save = true
        .in ~ canny.out
        .scheduler ~ Clock.signal

    DisplayPlane : ImagePlaneCorners
        .center = 0 0 0
        .size = 1 1
        .orientation = 0 0 0 1

    FilteredImage : TextureRendering
        .inputImage ~ canny.out
        .corners ~ DisplayPlane.corners
        .bgr = true
