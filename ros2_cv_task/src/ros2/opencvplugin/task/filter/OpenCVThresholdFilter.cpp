#include <ros2/opencvplugin/task/filter/OpenCVThresholdFilter.h>

namespace ros2::opencvplugin {

int OpenCVThresholdFilterClass = flow::RegisterObject("OpenCVThresholdFilter : binarizes image")
.add<OpenCVThresholdFilter>();

}
