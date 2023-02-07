#include <ros2/opencvplugin/task/utils/OpenCVTrackerDebug.h>

namespace ros2::opencvplugin {

int OpenCVTrackerDebugClass = flow::RegisterObject("OpenCVTrackerDebug")
.add< OpenCVTrackerDebug >();

}
