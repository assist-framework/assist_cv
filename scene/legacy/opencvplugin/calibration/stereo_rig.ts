// Native offline migration of the original stereo_rig.scn.
// The original two 1280x720 frames and 19 measured world-space landmarks
// are preserved under assist_assets. Original manually clicked 2D markers
// are also archived, though the historical camera-2 selector points at the
// camera-1 selection file, so metric stereo calibration still needs review.
// The saved camera intrinsics, distortion coefficients and seven-number
// camera poses are retained as references, not newly estimated camera poses.
// Both historical selectors refer to image1_points.txt (including camera 2).
// This historical filename is deliberately preserved, not silently repaired.
// The two-camera SIFT/RANSAC reconstruction below is an independent result
// from genuine images. Its reconstructed 3D positions have UNKNOWN SCALE
// and must not be passed off as the original 19 metric world-space markers.
// The malformed standalone /> in the old Camera2 XML is not carried forward.

@plugins:
    assist_cv, assist_image
@assist:
    Camera1Frame : OpenCVImageFileSource
        .filename = Assets/OpenCV/legacy/opencvplugin/calibration/data/exp/trial1/image1.png

    Camera2Frame : OpenCVImageFileSource
        .filename = Assets/OpenCV/legacy/opencvplugin/calibration/data/exp/trial1/image2.png

    Camera1Selection : OpenCVRecordedPointSelection
        .imageFile = Assets/OpenCV/legacy/opencvplugin/calibration/data/exp/trial1/image1.png
        .positionsFile = Assets/OpenCV/legacy/opencvplugin/calibration/data/exp/trial1/3d_positions.txt
        .pointsFile = image1_points.txt
        .intrinsic = 1006.2111100254994 1006.2111100254994 645.7290816161319 358.7257526352566
        .distortion = -3.5357651733189015 -12.257177326535967 0.002335904860759323 0.0032785125029843407 136.68436883037407 -3.5607565903887877 -12.351279515661387 136.53984698969347 0.0 0.0 0.0 0.0 0.0 0.0
        .priorExtrinsic = 1.0198 -0.549768 0.785006 0.793809 0.47925 -0.15102 -0.342607

    Camera2Selection : OpenCVRecordedPointSelection
        .imageFile = Assets/OpenCV/legacy/opencvplugin/calibration/data/exp/trial1/image2.png
        .positionsFile = Assets/OpenCV/legacy/opencvplugin/calibration/data/exp/trial1/3d_positions.txt
        .pointsFile = image1_points.txt
        .intrinsic = 940.1396103608577 940.1396103608577 551.2337507103035 458.8072931736514
        .distortion = -0.01566283295081691 0.13290029798986402 0.014566406425563666 -0.029520131165648767 -0.1480197458004949 0.027764365060914405 -0.10785052788898462 0.1583811491606521 0.0 0.0 0.0 0.0 0.0 0.0
        .priorExtrinsic = 0.963536 0.160218 0.700664 0.419631 0.834274 -0.325468 -0.148214

    StereoRelativeReconstruction : OpenCVStereoFeatureTriangulation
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
        .inputImage ~ Camera1Selection.undistorted
        .corners ~ Camera1Plane.corners
        .bgr = true

    Camera2Preview : TextureRendering
        .inputImage ~ Camera2Selection.undistorted
        .corners ~ Camera2Plane.corners
        .bgr = true
