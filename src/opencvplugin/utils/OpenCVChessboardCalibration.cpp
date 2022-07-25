#include <opencvplugin/utils/OpenCVChessboardCalibration.h>
#include <ros2/flow/ObjectFactory.h>

namespace ros2::opencvplugin::viewer {

#ifdef NOT_COMPILING
int OpenCVChessboardCalibrationClass = flow::RegisterObject("OpenCVChessboardCalibration")
.add<OpenCVChessboardCalibration>();
#endif

}
