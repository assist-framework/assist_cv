#include <opencvplugin/filter/OpenCVLinearTransform.h>

namespace ros2::opencvplugin::filter {

int OpenCVLinearTransformClass = flow::RegisterObject("OpenCVLinearTransform : Apply linear transform to image (adjust bightness and contrast)")
.add<OpenCVLinearTransform>();

}
