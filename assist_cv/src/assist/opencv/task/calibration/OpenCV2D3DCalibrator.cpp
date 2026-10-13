#include "OpenCV2D3DCalibrator.h"
#include <assist/core/ObjectFactory.h>

namespace assist::opencv::calibration {

int OpenCV2D3DCalibratorClass = core::ObjectFactory::RegisterObject()
.add<OpenCV2D3DCalibrator>();

}
