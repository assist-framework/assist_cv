// Native replay of historical intrinsecCalib.scn.
// The original scene calibrated a live camera with an 8x6 inner-corner
// checkerboard, 24 mm square spacing, and a manually triggered capture.
// The recorded camera views are not available in this repository.
// Until they are supplied, this scene reports missing measurements and
// leaves newly calibrated cameraMatrix and distortion outputs empty.
// The historical intrinsic and distortion values are only initial guesses,
// NOT newly verified calibration measurements.
// The archived recovered-image directory contains calib00.PNG, which does
// not show a detectable 8x6 checkerboard. We use this existing file to
// resolve the scene-relative directory through core::Filename; it is
// inspected only to report
// the missing observations; it must not be counted as a calibrated view.
// When real captures become available, configure imageDirectory with a
// series of at least three distinct 8x6 checkerboard images at differing
// orientations.
// Original interactive version: intrinsecCalib.scn.

@plugins:
    assist_cv
@assist:
    IntrinsicCalibration : OpenCVRecordedIntrinsicCalibration
        .imageDirectory = ../../assets/recovered/calib00.PNG
        .patternWidth = 8
        .patternHeight = 6
        .squareSize = 0.024
        .intrinsicGuess = 1165.064 1162.51 619.59 360.79
        .distortionGuess = 0.1760 -1.4712 -0.0047465 -0.00544 3.1093
