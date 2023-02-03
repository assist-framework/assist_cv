#include <opencvplugin/utils/OpenCVImageClick.h>

namespace ros2::opencvplugin::utils {

int OpenCVImageClickClass = flow::RegisterObject("OpenCVImageClick")
.add<OpenCVImageClick>();

}
