#include "HandEyeCalibration.h"
#include <assist/core/ObjectFactory.h>

namespace assist::opencv::calibration {

int HandEyeCalibrationClass = core::ObjectFactory::RegisterObject()
.add<HandEyeCalibration>();

}
