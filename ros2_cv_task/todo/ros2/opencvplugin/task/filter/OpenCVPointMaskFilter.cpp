#include <opencvplugin/filter/OpenCVPointMaskFilter.h>

namespace ros2::opencvplugin::filter {

int OpenCVPointMaskFilterClass = flow::RegisterObject("OpenCVPointMaskFilter")
.add<OpenCVPointMaskFilter>();

}
