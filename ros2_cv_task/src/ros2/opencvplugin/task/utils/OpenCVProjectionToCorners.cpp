#include <ros2/opencvplugin/task/utils/OpenCVProjectionToCorners.h>
#include <ros2/flow/ObjectFactory.h>

namespace ros2::opencvplugin::viewer {
int OpenCVProjectionToCornersClass = flow::RegisterObject("OpenCVProjectionToCorners")
.add<OpenCVProjectionToCorners>();

}
