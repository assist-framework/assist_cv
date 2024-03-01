#include "HandEyeCalibration.h"
#include <assist/core/ObjectFactory.h>

namespace assist::opencv::calibration {

int HandEyeCalibrationClass = core::RegisterObject("HandEyeCalibration")
.add_task<HandEyeCalibration>();

}
