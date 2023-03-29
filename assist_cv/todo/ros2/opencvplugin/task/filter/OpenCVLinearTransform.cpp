#include <opencv/filter/OpenCVLinearTransform.h>

namespace assist::opencv::filter {

int OpenCVLinearTransformClass = core::RegisterObject("OpenCVLinearTransform : Apply linear transform to image (adjust bightness and contrast)")
.add<OpenCVLinearTransform>();

}
