#include <assist/opencv/task/filter/OpenCVApplyMaskFilter.h>

namespace assist::opencv {

int OpenCVApplyMaskFilterClass = core::RegisterObject("OpenCVApplyMaskFilter")
.add_task<OpenCVApplyMaskFilter>();

}
