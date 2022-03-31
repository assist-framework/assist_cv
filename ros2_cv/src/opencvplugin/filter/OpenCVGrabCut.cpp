#include <opencvplugin/filter/OpenCVGrabCut.h>

namespace ros2::opencvplugin::filter {

int OpenCVGrabCutClass = flow::RegisterObject("OpenCVGrabCut wrapper as a sofa component")
.add<OpenCVGrabCut>();

}
