#include <assist/core/ObjectFactory.h>
#include "OpenCVHandEyeCalibration.h"

namespace assist::opencv::utils {

int OpenCVHandEyeCalibrationClass = core::RegisterObject("OpenCVHandEyeCalibration")
.add<OpenCVHandEyeCalibration>();

}
