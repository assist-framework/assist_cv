#include "HandEyeCalibration.h"
#include <assist/core/ObjectFactory.h>

namespace assist::opencv::calibration {

int HandEyeCalibrationClass = core::ObjectFactory::RegisterObject()
.add<HandEyeCalibration>(R"(* The `HandEyeCalibration` component computes the hand-eye calibration transform between
     * a robot end effector and an optical marker system. It takes multiple samples of rigid
     * transformations from both the robot and optical system, performs calibration using
     * OpenCV's `calibrateHandEye`, and outputs the resulting rigid transformation for
     * downstream tasks.)"
);

}
