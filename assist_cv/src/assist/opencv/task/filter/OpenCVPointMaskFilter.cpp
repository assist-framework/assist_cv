#include <assist/opencv/task/filter/OpenCVPointMaskFilter.h>

namespace assist::opencv {

int OpenCVPointMaskFilterClass = core::RegisterObject("OpenCVPointMaskFilter")
.add_task<OpenCVPointMaskFilter>();

}
