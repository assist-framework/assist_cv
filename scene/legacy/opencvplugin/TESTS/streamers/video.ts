// Demonstrate native video playback synchronized with the Assist scheduler.
// Read a shared video asset, generate image-plane corners, and display successive
// frames as an OpenGL texture without requiring a live camera.

@plugins:
    assist_cv, assist_image
@assist:
    Clock : RTScheduler
        .ellapsed = 40

    Video : OpenCVVideoStreamer
        .Filename = Assets/OpenCV/filter-demo.mp4
        .scheduler ~ Clock.signal

    DisplayPlane : ImagePlaneCorners
        .center = 0 0 0
        .size = 1 1
        .orientation = 0 0 0 1

    VideoImage : TextureRendering
        .inputImage ~ Video.image
        .corners ~ DisplayPlane.corners
        .bgr = true
