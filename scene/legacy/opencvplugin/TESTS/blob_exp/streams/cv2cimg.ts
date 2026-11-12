Convert video frames from OpenCV matrices to ASSIST image buffers and back.
Exercise the typed image-conversion round trip without a legacy CImg dependency,
while preserving image pixel storage and video-stream scheduling.

@plugins:
    assist_cv, assist_image
@assist:
    // Legacy cv -> CImg -> cv round-trip now uses typed ASSIST BufferImageData,
    // avoiding an obsolete CImg dependency while preserving exact pixel storage.
    Clock : RTScheduler
        .ellapsed = 40

    Video : OpenCVVideoStreamer
        .Filename = Assets/OpenCV/filter-demo.mp4

        .scheduler ~ Clock.signal

    cvConv1 : OpenCVToImageBuffer
        .image ~ Video.image

    cvConv2 : ImageBufferToOpenCV
        .buffer ~ cvConv1.buffer

    DisplayPlane : ImagePlaneCorners
        .center = 0 0 0
        .size = 1 1
        .orientation = 0 0 0 1

    Viewer : TextureRendering
        .inputImage ~ cvConv2.image
        .corners ~ DisplayPlane.corners
        .bgr = true
