#include <opencvplugin/filter/OpenCVScalingFilter.h>

namespace ros2::opencvplugin::filter {

int OpenCVScalingFilterClass = flow::RegisterObject("OpenCVScalingFilter scale up/down an image")
.add<OpenCVScalingFilter>();

}
