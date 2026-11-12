// Filtre gaussien applique a une sequence de coupes PNG coronales. Les images filtrees sont visualisees sur un plan.

@plugins:
    assist_cv
@assist:
    // Both images are inspectable through their OpenCV image data widgets.
    Clock : RTScheduler
        .ellapsed = 40

    CoronalSlices : OpenCVPngStreamer
        .directory = ../../../assets/opencv_coronal
        .file = coronal_slice_
        .seqImage = 10 30
        .scheduler ~ Clock.signal

    Blur : OpenCVGaussianFilter
        .in ~ CoronalSlices.image
