// Native migration of hand_eye_marker_to_camera.scn.
// Historical workflow: acquire synchronous OptiTrack gripper-to-base and
// ArUco target-to-camera poses, then calibrate the camera-to-gripper rigid
// transform with Daniilidis hand-eye calibration (method=4).
// Live hardware is unavailable and no measured synchronized pose series was
// archived. These two paths are explicit placeholders for REAL recordings,
// not synthetic calibration samples. The component must emit a warning and
// leave cam2gripper empty until actual measurements are supplied.
// Format per row: tx ty tz qx qy qz qw; consistent units and pairing.
// Original camera: fx=1137.1533 fy=1132.447 cx=635.07 cy=383.2743.
// Original ArUco square size: 0.066; inverse flags both false.
// Original interactive capture logic remains in hand_eye_marker_to_camera.scn.

@plugins:
    assist_cv
@assist:
    RecordedHandEye : OpenCVRecordedHandEye
        .gripper2base = data/hand_eye_marker_to_camera/gripper2base.txt
        .target2camera = data/hand_eye_marker_to_camera/target2camera.txt
