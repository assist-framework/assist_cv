#include <assist/opencv/task/filter/OpenCVMaskFilter.h>

namespace assist::opencv::filter {

int OpenCVImageMaskFilterClass = core::RegisterObject("OpenCVImageMaskFilter")
.add_task<OpenCVImageMaskFilter>();

}
