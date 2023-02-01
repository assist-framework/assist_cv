#include "OpenCVStereoCalibrator.h"
#include <ros2/flow/ObjectFactory.h>

namespace ros2::opencvplugin::utils {

int OpenCVStereoCalibratorClass = flow::RegisterObject("OpenCVStereoCalibrator")
.add<OpenCVStereoCalibrator>();

}
