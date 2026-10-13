#include <assist/opencv/task/filter/OpenCVPointMaskFilter.h>

namespace assist::opencv::filter {

int OpenCVPointMaskFilterClass = core::ObjectFactory::RegisterObject()
.add<OpenCVPointMaskFilter>();

}
