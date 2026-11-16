// Faithful TS wrapper of the historical interactive hand-eye calibration.
// The live OptiTrack and OpenCV components are intentionally retained: the
// scene is LEGACY because their implementations live in the top-level sofa/
// tree. Do not replace the acquisition flow with invented recorded poses.

@plugins:
    assist_sofa, OptiTrackPlugin, OpenCVPlugin, RegistrationConstraint
@assist:
    HistoricalHandEyeCalibration : SofaRoot
        @xml [
            <?xml version="1.0"?>

            <Node name="root" dt="0.01" gravity="0 0 0">
                <RequiredPlugin pluginName="OptiTrackPlugin"/>
                <RequiredPlugin pluginName="OpenCVPlugin"/>
                <RequiredPlugin pluginName="RegistrationConstraint"/>

                <VisualStyle displayFlags="hideCollisionModels"/>

                <ConnectToOptiTrack name="optitrack" drawScale="0.001"/>

                <ButtonScheduler name="buttonAcquire" text="Acquire" visible="true"/>
                <ButtonScheduler name="buttonCalibrate" text="Calibrate" visible="true"/>

                <GenericScheduler name="scheduler"/>
                <OpenCVCameraStreamer name="camera" scheduler="@scheduler.scheduler" cameraID="-1"/>

                <OpenCVDefaultIntrinsicMatrix name="instrinsic_calib"
                    intrinsicMatrix="1137.1533 0 635.07 1132.447 383.2743 0.127176151 -1.02523398 0.00202792697 -0.00130181224 1.80320084"/>

                <OpenCVArucoFractalTracker name="tracker"
                    image="@camera.image"
                    intrinsicMatrix="@instrinsic_calib.intrinsicMatrix"
                    squareSize="0.066"
                    track="true"
                    draw="true"/>

                <OpenCVRigidToPoseWrapper name="wrapper"
                    scheduler="@buttonAcquire.scheduler"
                    input="@optitrack.trackedRigidMarkers"/>

                <OpenCVHandEyeCalibration name="calib_tool2cam"
                    acquisitionScheduler="@buttonAcquire.scheduler"
                    calibrationScheduler="@buttonCalibrate.scheduler"
                    target2camera="@tracker.poseOutput"
                    gripper2base="@wrapper.output"
                    method="4"
                    draw="true"
                    inverseTarget2camera="false"
                    inverseGripper2base="false"/>

                <OpenCVPoseToRigidWrapper name="wrapper_rigid"
                    scheduler="@buttonCalibrate.scheduler"
                    input="@calib_tool2cam.cam2gripper"/>

                <OpenCVProjectionComposite name="proj"
                    intrinsicMatrix="@instrinsic_calib.intrinsicMatrix"/>
                <OpenCVProjectionToCorners name="mvc"
                    projectionMatrix="@proj.projectionMatrix"
                    resolution="@camera.resolution"
                    drawCamera="true"
                    depth="0.001"/>

                <OpenCVViewer name="viewer"
                    image="@tracker.imageOutput"
                    corners="@mvc.corners"
                    drawcolor="1 1 1 1"/>
                <OpenCVCameraPositioner name="cpos"
                    projectionMatrix="@proj.projectionMatrix"
                    resolution="@camera.resolution"
                    drawzNear="0.0001"
                    drawzFar="1"/>
            </Node>
        ]
