#include <assist/opencv/task/filter/OpenCVLinearTransform.h>

namespace assist::opencv::filter {

int OpenCVLinearTransformClass = core::ObjectFactory::RegisterObject()
.add<OpenCVLinearTransform>();

}
