@plugins:
    assist_cv, assist_image
@assist:
    Clock : RTScheduler
        .ellapsed = 40

    // The original markers2.mov recording is not present in the repository.
    // Replay an actual bundled video rather than initializing an absent stream.
    Video : OpenCVVideoStreamer
        .Filename = Assets/OpenCV/filter-demo.mp4
        .scheduler ~ Clock.signal

    patmat : OpenCVPatchMatchFilter
        .in ~ Video.image
        .threshold = 0.001
        .nmatches = 5
        // Portable demo templates: a crop of the bundled filter-demo first frame.
        // The historical template collection is unavailable, so the original
        // experiment's marker recognition must not be inferred from this test.
        .templates = Assets/OpenCV/templates

    MatchesVideo : OpenCVVideoFileExport
        .filename = ./markers0.mov
        .in ~ patmat.out
        .scheduler ~ Clock.signal

    DisplayPlane : ImagePlaneCorners
        .center = 0 0 0
        .size = 1 1
        .orientation = 0 0 0 1

    MatchesImage : TextureRendering
        .inputImage ~ patmat.out
        .corners ~ DisplayPlane.corners
        .bgr = true
