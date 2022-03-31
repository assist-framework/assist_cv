#include <opencvplugin/utils/OpenCVProjectivePointSelector.inl>
#include <ros2/flow/ObjectFactory.h>

namespace ros2::opencvplugin::utils {

int OpenCVProjectivePointSelectorClass = flow::RegisterObject("OpenCVProjectivePointSelector")
.add<OpenCVProjectivePointSelector>();

}
