#include <opencvplugin/filter/OpenCVSobelFilter.h>

namespace ros2::opencvplugin::filter {

int OpenCVSobelFilterClass = flow::RegisterObject("OpenCVSobelFilter : OpenCV's sobel filter wrapper")
.add<OpenCVSobelFilter>();

}
