#include <opencvplugin/filter/OpenCVFilter2D.h>

namespace ros2::opencvplugin::filter {

int OpenCVFilter2DClass = flow::RegisterObject("OpenCVFilter2D : OpenCV's custom made signal augmenting convolution operator")
.add<OpenCVFilter2D>();

}
