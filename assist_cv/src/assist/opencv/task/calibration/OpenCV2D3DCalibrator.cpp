#include "OpenCV2D3DCalibrator.h"
#include <assist/core/ObjectFactory.h>

namespace assist::opencv {

int OpenCV2D3DCalibratorClass = core::RegisterObject("OpenCV2D3DCalibrator")
.add_task<OpenCV2D3DCalibrator>();

}
