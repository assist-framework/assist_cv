#include <assist/opencv/task/filter/OpenCVFilter2D.h>

namespace assist::opencv::filter {

int OpenCVFilter2DClass = core::ObjectFactory::RegisterObject()
.add<OpenCVFilter2D>();

}
