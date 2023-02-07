#include <ros2/opencvplugin/task/filter/OpenCVBoxFilter.h>

namespace ros2::opencvplugin {

int OpenCVBoxFilterClass = flow::RegisterObject("OpenCVBoxFilter")
.add<OpenCVBoxFilter>();

}
