// Native migration of the original two-camera epipolar triangulation demo.
// The original 1280x720 images are preserved under data/exp/trial1.
// Historical selected 2D correspondences are absent, so native SIFT matching
// and geometric RANSAC estimate them from the actual original images.
// Camera intrinsic parameters are taken from the historical camera nodes.
// Relative pose reconstruction has an UNKNOWN metric scale; it is not the
// original manually calibrated scientific 3D result.
// The separate original 3d_positions.txt remains available for comparison,
// but is not incorrectly treated as matched ground-truth observations.

@plugins:
    assist_cv, assist_image
@assist:
    Camera1Frame : OpenCVImageFileSource
        .filename = Assets/OpenCV/legacy/opencvplugin/calibration/data/exp/trial1/image1.png

    Camera2Frame : OpenCVImageFileSource
        .filename = Assets/OpenCV/legacy/opencvplugin/calibration/data/exp/trial1/image2.png

    StereoReconstruction : OpenCVStereoFeatureTriangulation
        .image1 ~ Camera1Frame.image
        .image2 ~ Camera2Frame.image
        .intrinsic1 = 1006.2111100254994 1006.2111100254994 645.7290816161319 358.7257526352566
        .intrinsic2 = 940.1396103608577 940.1396103608577 551.2337507103035 458.8072931736514

    Camera1Plane : ImagePlaneCorners
        .center = -0.6 0 0
        .size = 1 0.5625
        .orientation = 0 0 0 1

    Camera2Plane : ImagePlaneCorners
        .center = 0.6 0 0
        .size = 1 0.5625
        .orientation = 0 0 0 1

    Camera1Preview : TextureRendering
        .inputImage ~ Camera1Frame.image
        .corners ~ Camera1Plane.corners
        .bgr = true

    Camera2Preview : TextureRendering
        .inputImage ~ Camera2Frame.image
        .corners ~ Camera2Plane.corners
        .bgr = true
