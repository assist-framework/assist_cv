#include <assist/core/ObjectFactory.h>
#include <assist/opencv/task/calibration/TestCalibration.h>
#include <assist/image/data/ImageFactory.h>

namespace assist::opencv::calibration  {

int OpenCVCalibrationTest = core::RegisterObject("CalibrationTest")
.add_task<TestCalibration>();

}
