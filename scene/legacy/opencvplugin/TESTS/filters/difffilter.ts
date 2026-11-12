// Demonstrate the native OpenCV difference filter using two playback rates.
// The same deterministic input video is sampled at different scheduler cadences,
// making the absolute difference between offset frames visible on an image plane.

@plugins:
    assist_cv, assist_image
@assist:
    // Both video inputs use the same shared, reproducible test asset.
    Clock : RTScheduler
        .ellapsed = 40

    SlowClock : RTScheduler
        .ellapsed = 80

    Video : OpenCVVideoStreamer
        .Filename = Assets/OpenCV/filter-demo.mp4
        .scheduler ~ Clock.signal

    DiffVideo : OpenCVVideoStreamer
        .Filename = Assets/OpenCV/filter-demo.mp4
        .scheduler ~ SlowClock.signal

    diff : OpenCVDiffFilter
        .in ~ Video.image
        .image2 ~ DiffVideo.image

    DisplayPlane : ImagePlaneCorners
        .center = 0 0 0
        .size = 1 1
        .orientation = 0 0 0 1

    FilteredImage : TextureRendering
        .inputImage ~ diff.out
        .corners ~ DisplayPlane.corners
        .bgr = true
