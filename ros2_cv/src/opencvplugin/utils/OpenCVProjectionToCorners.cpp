#include <opencvplugin/utils/OpenCVProjectionToCorners.h>
#include <ros2/flow/ObjectFactory.h>

namespace ros2::opencvplugin::viewer {
#ifdef NOT_COMPILING
int OpenCVProjectionToCornersClass = flow::RegisterObject("OpenCVProjectionToCorners")
.add<OpenCVProjectionToCorners>();
#endif

}
