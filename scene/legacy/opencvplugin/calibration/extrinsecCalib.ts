// Native offline extrinsic-camera calibration using the measurements
// preserved in extrinsecCalib_new.ts (10 matched 3D/2D marker positions).
// The original live OptiTrack acquisition, camera stream and hand-eye
// registration require unavailable hardware. Do not interpret this offline
// solvePnP result as a validated OptiTrack-to-camera transformation.
// The original experiment remains available in extrinsecCalib.scn.

@plugins:
    assist_cv, assist_image
@assist:
    CalibrationImage : OpenCVImageFileSource
        .filename = dev/image/assist_cimg/scenes/legacy/assets/recovered/calib00.PNG

    RecordedCameraPose : OpenCVRecordedExtrinsicCalibration
        .intrinsic = 1165.064 1162.51 619.59 360.79
        .markers3D = 0.306709 0.190836 0.208125 0.275941 0.0740387 0.172824 0.224669 0.124334 0.168501 0.184757 0.0653718 0.139638 0.155863 0.100334 0.131697 0.219168 0.144587 0.117409 0.18131 0.107506 0.0892923 0.219803 0.0450389 0.0885149 0.262274 0.0856396 0.114586 0.289003 0.123255 0.0997304
        .markers2D = 143.21 33.266 239.194 308.019 357.832 221.774 441.915 352.99 525.23 304.939 416.575 265.512 512.944 373.935 395.842 480.509 291.41 384.408 223.453 360.998

    ImagePlane : ImagePlaneCorners
        .center = 0 0 0
        .size = 1 1
        .orientation = 0 0 0 1

    CalibrationPreview : TextureRendering
        .inputImage ~ CalibrationImage.image
        .corners ~ ImagePlane.corners
        .bgr = true
