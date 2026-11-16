// Faithful TS wrapper of the historical live intrinsic-calibration scene.
// It intentionally keeps the camera, button-triggered capture, checkerboard
// calibration and visual feedback. OpenCVPlugin and OptiTrackPlugin are
// top-level sofa/ dependencies, so the scene is classified LEGACY.

@plugins:
    assist_sofa, OptiTrackPlugin, OpenCVPlugin, RegistrationConstraint
@assist:
    HistoricalIntrinsicCalibration : SofaRoot
        @xml [
            <?xml version="1.0"?>

            <Node name="root" dt="0.01" gravity="0 0 0">
                <RequiredPlugin pluginName="OptiTrackPlugin"/>
                <RequiredPlugin pluginName="OpenCVPlugin"/>
                <RequiredPlugin pluginName="RegistrationConstraint"/>

                <VisualStyle displayFlags="hideCollisionModels"/>

                <ButtonScheduler name="c1" text="Calibrate Intrinsec" visible="true"/>

                <GenericScheduler name="scheduler"/>
                <OpenCVCameraStreamer name="camera"
                    scheduler="@scheduler.scheduler"
                    cameraID="0"/>

                <OpenCVChessboardCalibration name="instrinsic_calib"
                    image="@camera.image"
                    scheduler="@c1.scheduler"
                    squareSize="0.024"
                    chessboardDimensions="8 6"
                    intrinsicMatrix="1165.064 0 619.59 1162.51 360.79 0.1760 -1.4712 -0.0047465 -0.00544 3.1093"
                    scale="1.0"/>

                <OpenCVProjectionComposite name="proj"
                    intrinsicMatrix="@instrinsic_calib.intrinsicMatrix"/>
                <OpenCVProjectionToCorners name="mvc"
                    projectionMatrix="@proj.projectionMatrix"
                    resolution="@camera.resolution"
                    drawCamera="true"
                    depth="0.1"/>

                <OpenCVViewer name="viewer"
                    image="@camera.image"
                    corners="@mvc.corners"
                    drawcolor="1 1 1 1"/>
                <OpenCVCameraPositioner name="cpos"
                    projectionMatrix="@proj.projectionMatrix"
                    resolution="@camera.resolution"
                    drawzNear="0.0001"
                    drawzFar="1"/>
            </Node>
        ]
