// Stream a sequence of coronal PNG slices indexed from 10 through 30.
// Render the RGB images on a flat texture without camera calibration.

@plugins:
    assist_cv, assist_image
@assist:
    // The historical image sequence is kept with this native plugin.
    Clock : RTScheduler
        .ellapsed = 40

    CoronalSlices : OpenCVPngStreamer
        .directory = ../../../assets/opencv_coronal
        .file = coronal_slice_
        .seqImage = 10 30
        .scheduler ~ Clock.signal

    // The streamer emits RGB; this is a 2D display plane, not calibrated geometry.
    SlicePlane : ImagePlaneCorners
        .center = 0 0 0
        .size = 1 1
        .orientation = 0 0 0 1

    SliceView : TextureRendering
        .inputImage ~ CoronalSlices.image
        .corners ~ SlicePlane.corners
        .bgr = false
