// Native offline migration of point_selector_calibrated.scn.
// Preserve original image, 3D landmarks, intrinsics, distortion, and the
// historical 7-number pose reference without treating that reference as
// a newly calculated pose. The original image1_points.txt 2D selections
// are archived; calibration must validate their correspondence quality.
// Optical correction and experimental 3D-data loading still run natively.
// The original interactive point editor is not emulated headlessly.

@plugins:
    assist_cv, assist_image
@assist:
    RecordedPointSelection : OpenCVRecordedPointSelection
        .imageFile = Assets/OpenCV/legacy/opencvplugin/calibration/data/exp/trial1/image1.png
        .positionsFile = Assets/OpenCV/legacy/opencvplugin/calibration/data/exp/trial1/3d_positions.txt
        .pointsFile = image1_points.txt
        .intrinsic = 1006.2111100254994 1006.2111100254994 645.7290816161319 358.7257526352566
        .distortion = -3.5357651733189015 -12.257177326535967 0.002335904860759323 0.0032785125029843407 136.68436883037407 -3.5607565903887877 -12.351279515661387 136.53984698969347 0.0 0.0 0.0 0.0 0.0 0.0
        .priorExtrinsic = 1.0198 -0.549768 0.785006 0.793809 0.47925 -0.15102 -0.342607

    CameraPlane : ImagePlaneCorners
        .center = 0 0 0
        .size = 1 0.5625
        .orientation = 0 0 0 1

    UndistortedImagePreview : TextureRendering
        .inputImage ~ RecordedPointSelection.undistorted
        .corners ~ CameraPlane.corners
        .bgr = true
