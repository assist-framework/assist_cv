#include <opencvplugin/filter/OpenCVErodeMask.h>

namespace ros2::opencvplugin::filter {

int OpenCVErodeMaskClass = flow::RegisterObject("OpenCVErodeMask : wraps openCV's erosion function")
.add<OpenCVErodeMask>();

}
