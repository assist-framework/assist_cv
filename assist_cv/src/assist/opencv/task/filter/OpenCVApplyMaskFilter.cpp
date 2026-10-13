#include <assist/opencv/task/filter/OpenCVApplyMaskFilter.h>

namespace assist::opencv::filter {

int OpenCVApplyMaskFilterClass = core::ObjectFactory::RegisterObject()
.add<OpenCVApplyMaskFilter>();

}
