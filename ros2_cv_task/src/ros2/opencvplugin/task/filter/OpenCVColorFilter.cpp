#include <opencvplugin/filter/OpenCVColorFilter.h>

namespace ros2::opencvplugin::filter {

int OpenCVColorFilterClass = flow::RegisterObject("OpenCVColorFilter : filters colors in a predfined RGB range")
.add<OpenCVColorFilter>();

}
