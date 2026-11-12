// Mask a prerecorded video using Canny edge detection.
// Display the masked output using the native OpenCV and image plugins.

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

    imgMask : OpenCVImageMaskFilter
        .in ~ Video.image
        .mask ~ canny.out
        .color = 255 255 255 0
        .colorReplace = 0 0 0 0

    DisplayPlane : ImagePlaneCorners
        .center = 0 0 0
        .size = 1 1
        .orientation = 0 0 0 1

    FilteredImage : TextureRendering
        .inputImage ~ imgMask.out
        .corners ~ DisplayPlane.corners
        .bgr = true
