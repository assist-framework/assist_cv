// Native replay of historical intrinsecCalib.scn.
// The original scene calibrated a live camera with an 8x6 inner-corner
// checkerboard, 24 mm square spacing, and a manually triggered capture.
// Eleven real historical PNG captures are available in the original rayan
// dataset. The native Filename parameter must point at an existing file
// within this directory as its anchor; a bare directory resolves as empty.
// Their image resolutions differ, so they cannot be used together
// as if they shared one camera intrinsic matrix and crop configuration.
// The native calibration must reject this mixed-resolution input rather
// than invent a common pixel coordinate system or claim a valid result.
// Historical intrinsic and distortion values remain initial guesses only.
// A new calibrated result requires at least three compatible real views
// sharing a documented image coordinate system and detector resolution.
// Original interactive version: intrinsecCalib.scn.

@plugins:
    assist_cv
@assist:
    IntrinsicCalibration : OpenCVRecordedIntrinsicCalibration
        .imageDirectory = sofa/opencvplugin/scenes/calibration/data/rayan/calib00.PNG
        .patternWidth = 8
        .patternHeight = 6
        .squareSize = 0.024
        .intrinsicGuess = 1165.064 1162.51 619.59 360.79
        .distortionGuess = 0.1760 -1.4712 -0.0047465 -0.00544 3.1093
