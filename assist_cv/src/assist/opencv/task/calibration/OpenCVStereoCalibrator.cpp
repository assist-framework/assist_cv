#include "OpenCVStereoCalibrator.h"
#include <assist/core/ObjectFactory.h>

namespace assist::opencv::calibration {

int OpenCVStereoCalibratorClass = core::ObjectFactory::RegisterObject()
.add<OpenCVStereoCalibrator>();

}
