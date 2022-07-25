#include <opencvplugin/filter/OpenCVMaskFilter.h>

namespace ros2::opencvplugin::filter {

int OpenCVImageMaskFilterClass = flow::RegisterObject("OpenCVImageMaskFilter")
.add<OpenCVImageMaskFilter>();

}
