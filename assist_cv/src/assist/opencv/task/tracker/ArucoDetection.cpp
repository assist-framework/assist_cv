#include <assist/core/ObjectFactory.h>
#include <assist/opencv/task/tracker/ArucoDetection.h>

namespace assist::opencv::aruco  {

int OpenCVArucoDetection= core::ObjectFactory::RegisterObject()
.add<ArucoDetection>(R"(* The `ArucoDetection` node detects Aruco and Charuco markers in an input image,
    * optionally draws detected markers, tracks a specified marker, and computes the
    * Charuco board pose. It supports both manual and automatic calibration modes
    * for the camera intrinsic parameters and outputs rotation, translation, and
    * number of detected corners.)"
);

}
