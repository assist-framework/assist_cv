#include <ros2/flow/ObjectFactory.h>
#include "OpenCVHandEyeCalibration.h"

namespace ros2::opencvplugin::utils {

int OpenCVHandEyeCalibrationClass = flow::RegisterObject("OpenCVHandEyeCalibration")
.add<OpenCVHandEyeCalibration>();

}
