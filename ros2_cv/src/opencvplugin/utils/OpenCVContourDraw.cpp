#include <opencvplugin/utils/OpenCVContourDraw.inl>
#include <ros2/flow/ObjectFactory.h>

namespace ros2::opencvplugin::utils {

int OpenCVContourDrawClass = flow::RegisterObject("OpenCVContourDraw")
.add<OpenCVContourDraw>();

}

