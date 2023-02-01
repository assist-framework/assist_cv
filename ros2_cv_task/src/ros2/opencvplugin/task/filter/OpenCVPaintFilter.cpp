#include <opencvplugin/filter/OpenCVPaintFilter.h>

namespace ros2::opencvplugin::filter {

int OpenCVPaintFilterClass = flow::RegisterObject("OpenCVPaintFilter")
.add<OpenCVPaintFilter>();

}
