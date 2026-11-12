// Demonstrate color-based segmentation using the native OpenCVColorFilter.
// The filter selects the green checkerboard cells in a reproducible video,
// recolors those cells bright red, and displays its output on a textured image plane.

@plugins:
    assist_cv, assist_image
@assist:
    // This generic filter example uses the deterministic shared video asset.
    Clock : RTScheduler
        .ellapsed = 40

    Video : OpenCVVideoStreamer
        .Filename = Assets/OpenCV/filter-demo.mp4
        .scheduler ~ Clock.signal

    color : OpenCVColorFilter
        .in ~ Video.image
        .color_min = 45 220 0
        .color_max = 105 255 35
        .colorInside = 255 40 30 255
        .changeInside = true
        .changeOutside = false

    DisplayPlane : ImagePlaneCorners
        .center = 0 0 0
        .size = 1 1
        .orientation = 0 0 0 1

    FilteredImage : TextureRendering
        .inputImage ~ color.out
        .corners ~ DisplayPlane.corners
        .bgr = true
