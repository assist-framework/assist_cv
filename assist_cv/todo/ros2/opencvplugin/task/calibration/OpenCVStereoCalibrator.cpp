#include "OpenCVStereoCalibrator.h"
#include <assist/core/ObjectFactory.h>

namespace assist::opencv::utils {

int OpenCVStereoCalibratorClass = core::RegisterObject("OpenCVStereoCalibrator")
.add<OpenCVStereoCalibrator>();

}
