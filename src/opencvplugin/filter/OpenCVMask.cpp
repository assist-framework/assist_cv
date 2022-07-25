#include <opencvplugin/filter/OpenCVMask.h>

namespace ros2::opencvplugin::filter {

int OpenCVMaskClass = flow::RegisterObject("OpenCVMask : compute mask from image")
.add<OpenCVMask>();

}
