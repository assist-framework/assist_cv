#include <opencvplugin/filter/OpenCVGaussianFilter.h>

namespace ros2::opencvplugin::filter {

int OpenCVGaussianFilterClass = flow::RegisterObject("OpenCVGaussianFilter : OpenCV's gaussian blur wrapper")
.add<OpenCVGaussianFilter>();

}
