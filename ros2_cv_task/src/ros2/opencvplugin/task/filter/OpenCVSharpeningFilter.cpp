#include <ros2/opencvplugin/task/filter/OpenCVSharpeningFilter.h>

namespace ros2::opencvplugin::filter {

int OpenCVSharpeningFilterClass = flow::RegisterObject("OpenCVSharpeningFilter")
.add<OpenCVSharpeningFilter>();

}
