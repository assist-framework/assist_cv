// Native offline migration of point_selector.scn.
// The original experimental image and 3D landmarks are available.
// The original manually selected image1_points.txt measurements are archived.
// The component reads real data and performs optical undistortion, but
// must not claim a 3D/2D extrinsic calibration unless those measured
// pixel selections are actually available and matched.
// Original projective selection required an interactive OpenCV viewer;
// this replay preserves the computational path rather than simulating clicks.

@plugins:
    assist_cv, assist_image
@assist:
    RecordedPointSelection : OpenCVRecordedPointSelection
        .imageFile = Assets/OpenCV/legacy/opencvplugin/calibration/data/exp/trial1/image1.png
        .positionsFile = Assets/OpenCV/legacy/opencvplugin/calibration/data/exp/trial1/3d_positions.txt
        .pointsFile = image1_points.txt
        .intrinsic = 1006.2111100254994 1006.2111100254994 645.7290816161319 358.7257526352566
        .distortion = -3.5357651733189015 -12.257177326535967 0.002335904860759323 0.0032785125029843407 136.68436883037407 -3.5607565903887877 -12.351279515661387 136.53984698969347 0.0 0.0 0.0 0.0 0.0 0.0

    CameraPlane : ImagePlaneCorners
        .center = 0 0 0
        .size = 1 0.5625
        .orientation = 0 0 0 1

    UndistortedImagePreview : TextureRendering
        .inputImage ~ RecordedPointSelection.undistorted
        .corners ~ CameraPlane.corners
        .bgr = true
