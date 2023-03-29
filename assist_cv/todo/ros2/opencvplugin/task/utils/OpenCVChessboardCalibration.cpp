#include <opencv/utils/OpenCVChessboardCalibration.h>
#include <assist/core/ObjectFactory.h>

namespace assist::opencv::viewer {

#ifdef NOT_COMPILING
int OpenCVChessboardCalibrationClass = core::RegisterObject("OpenCVChessboardCalibration")
.add<OpenCVChessboardCalibration>();
#endif

}
