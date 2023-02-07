#include <ros2/opencvplugin/task/filter/OpenCVApplyMaskFilter.h>

namespace ros2::opencvplugin::filter {

int OpenCVApplyMaskFilterClass = flow::RegisterObject("OpenCVApplyMaskFilter")
.add<OpenCVApplyMaskFilter>();

}
