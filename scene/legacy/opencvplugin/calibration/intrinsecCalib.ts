// Live intrinsic calibration migrated from intrinsecCalib.scn. The camera
// image is captured only when Acquire is pressed on the calibration node.
// Each accepted 8x6 checkerboard view refreshes the calibration from all
// captured views, as in the historical button-driven scene. The original
// intrinsics remain the projection estimate until calibration succeeds.

@plugins:
    assist_cv, assist_image
@assist:
    Clock : RTScheduler
        .ellapsed = 10

    Camera : OpenCVCameraStreamer
        .cameraID = 0
        .scheduler ~ Clock.signal

    IntrinsicCalibration : OpenCVChessboardCalibration
        .image ~ Camera.image
        .chessboardDimensions = 8 6
        .squareSize = 0.024
        .scale = 1.0
        .initialIntrinsic = 1165.064 0 619.59 1162.51 360.79 0.1760 -1.4712 -0.0047465 -0.00544 3.1093

    CameraPose : assist::core::Rigid<3,double>
        .value = 0 0 0 0 0 0 1

    Projection : ProjectionMatrixComposite
        .intrinsicMatrix ~ IntrinsicCalibration.intrinsicMatrix
        .extrinsicMatrix ~ CameraPose.value
        .projectionMatrix ~ ProjectionData.value

    ProjectionData : assist::image::ProjectionMatrixData

    CameraCorners : ProjectionMatrixToCorners
        .projectionMatrix ~ ProjectionData.value
        .resolution ~ Camera.resolution
        .depth = 0.1
        .drawCamera = true

    CameraView : ProjectiveSceneCamera
        .projection ~ ProjectionData.value
        .resolution ~ Camera.resolution
        .zNear = 0.0001
        .zFar = 1

    CameraImage : TextureRendering
        .inputImage ~ Camera.image
        .corners ~ CameraCorners.corners
        .bgr = true
