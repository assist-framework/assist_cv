// Native migration of historical test2.scn.
// Original experiment: a PNG image from Paris12022018/01/exportImage.png
// combined with a measured 3x4 projective calibration matrix. Preserve all
// twelve coefficients exactly (row-major):
// [275.376 -304.423 586.084 204.644;
//  -481.461 -472.057 112.061 278.161;
//  0.37767 -0.919495 -0.109058 0.748365].
// OpenCVHistoricalProjectivePNG owns this immutable historical default,
// publishes the genuine projection and decodes the image only if it exists.
// The original PNG is archived under assist_assets. Load these actual pixels
// while preserving the historical measured projection coefficients unchanged.
// The original absolute file location is retained below as provenance only;
// historical interactive calibrator mode=0, listening=1 is not reconstructed.
// Original draw clipping: zNear=0.001, zFar=3.
// The alternative viewport and geometry were commented out in test2.scn,
// so they are not active elements of the migrated scene.
// test2.scn remains intact for comparison.

@plugins:
    assist_cv, assist_image

@assist:
    OriginalPNG : OpenCVHistoricalProjectivePNG
        .originalFilename = dev/lib/assist_assets/assets/Projects/Conect/legacy/ConectPlugin/scenes/Paris12022018/01/exportImage.png
        .zNear = 0.001
        .zFar = 3

    CalibratedCamera : ProjectiveSceneCamera
        .projection ~ OriginalPNG.projectionMatrix
        .resolution ~ OriginalPNG.resolution
        .zNear = 0.001
        .zFar = 3
