#include <assist/opencv/task/filter/OpenCVMaskFilter.h>

namespace assist::opencv::filter {

int OpenCVImageMaskFilterClass = core::ObjectFactory::RegisterObject()
.add<OpenCVImageMaskFilter>();

}
