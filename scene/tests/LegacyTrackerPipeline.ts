// Native regression fixture for the historical undistort -> threshold ->
// nearest-neighbour tracking chain. Uses an existing assist_assets image.
@plugins:
    assist_cv, assist_image
@assist:
    Image : OpenCVImageFileSource
        .filename = Assets/OpenCV/filter-demo-first-frame.png

    Projection : ProjectionMatrixData
        .value = 1000 0 320 0 0 1000 240 0 0 0 1 0

    Undistort : OpenCVUndistortFilter
        .in ~ Image.image
        .projectionMatrix ~ Projection.value
        .distortionCoefficients = 0 0 0 0 0

    Threshold : OpenCVThresholdTracker
        .image ~ Undistort.out
        .value = 200
        .threshold_type = 0

    Ordered : OpenCVRenumberTracker
        .input ~ Threshold.out
        .init ~ Threshold.out
