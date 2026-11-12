// Demonstrate an OpenCV box-region filter on a prerecorded 160x120 video.
// Stream frames every 40 ms and preserve the rectangle x=24..136, y=18..102.

@plugins:
    assist_cv, assist_image
@assist:
    Clock : RTScheduler
        .ellapsed = 40

    Video : OpenCVVideoStreamer
        .Filename = Assets/OpenCV/filter-demo.mp4
        .scheduler ~ Clock.signal

    boxfltr : OpenCVBoxFilter
        .in ~ Video.image
        .boxes = 24 136 18 102

    DisplayPlane : ImagePlaneCorners
        .center = 0 0 0
        .size = 1 1
        .orientation = 0 0 0 1

    FilteredImage : TextureRendering
        .inputImage ~ boxfltr.out
        .corners ~ DisplayPlane.corners
        .bgr = true
