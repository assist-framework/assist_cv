#include <opencvplugin/PnPCalibration.h>
#include <ros2/flow/ObjectFactory.h>

namespace ros2::opencvplugin::viewer {

int PnPCalibrationClass = flow::RegisterObject("PnPCalibration")
.add<PnPCalibration>();

}
