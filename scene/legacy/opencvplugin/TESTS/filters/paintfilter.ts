// Demonstrate interactive painting on the detected edges of a video stream.
// Brush strokes persist until cleared; the processed image is displayed.

@plugins:
    assist_cv, assist_image
@assist:
    // Native interactive paint filter. Set brushPosition and press Paint.
    // Strokes persist on the streamed image until Clear is pressed.
    Clock : RTScheduler
        .ellapsed = 40

    Video : OpenCVVideoStreamer
        .Filename = Assets/OpenCV/filter-demo.mp4
        .scheduler ~ Clock.signal

    Canny : OpenCVCannyFilter
        .in ~ Video.image

    Paint : OpenCVPaintFilter
        .in ~ Canny.out
        .color = 0 210 0
        .radius = 6

    DisplayPlane : ImagePlaneCorners
        .center = 0 0 0
        .size = 1 1
        .orientation = 0 0 0 1

    PaintedImage : TextureRendering
        .inputImage ~ Paint.out
        .corners ~ DisplayPlane.corners
        .bgr = true
