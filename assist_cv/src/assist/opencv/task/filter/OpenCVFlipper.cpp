#include <assist/opencv/task/filter/OpenCVFlipper.h>

namespace assist::opencv::filter {

int OpenCVFlipperClass = core::ObjectFactory::RegisterObject()
.add<OpenCVFlipper>();

}
