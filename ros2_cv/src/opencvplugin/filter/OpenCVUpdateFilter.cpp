#include <opencvplugin/filter/OpenCVUpdateFilter.h>

namespace ros2::opencvplugin::filter {

int OpenCVUpdateFilterClass = flow::RegisterObject("OpenCVUpdateFilter")
.add<OpenCVUpdateFilter>();

}
