#include <ros2/opencvplugin/task/filter/OpenCVThresholdFilter.h>

namespace ros2::opencvplugin::filter {

int OpenCVThresholdFilterClass = flow::RegisterObject("OpenCVThresholdFilter : binarizes image")
.add<OpenCVThresholdFilter>();

}
