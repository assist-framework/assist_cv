// Scene loader : Native replacement for the historical OpenCVDataLoader demo. The image is stored in the shared ASSIST asset repository.

@plugins:
    assist_image, assist_cv
@assist:
    // Native replacement for the historical OpenCVDataLoader demo.
    // The image is stored in the shared ASSIST asset repository.
    Image : OpenCVImageFileSource
        .filename = Assets/OpenCV/checkerboard.png
