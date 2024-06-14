#include <assist/opencv/task/filter/OpenCVLinearTransform.h>

namespace assist::opencv::filter {

int OpenCVLinearTransformClass = core::RegisterObject("OpenCVLinearTransform : Apply linear transform to image (adjust bightness and contrast)")
.add_task<OpenCVLinearTransform>();

}
