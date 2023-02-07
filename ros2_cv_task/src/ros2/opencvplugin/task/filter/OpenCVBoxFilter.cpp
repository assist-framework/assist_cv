#include <ros2/opencvplugin/task/filter/OpenCVBoxFilter.h>

namespace ros2::opencvplugin::filter {

int OpenCVBoxFilterClass = flow::RegisterObject("OpenCVBoxFilter")
.add<OpenCVBoxFilter>();

}
