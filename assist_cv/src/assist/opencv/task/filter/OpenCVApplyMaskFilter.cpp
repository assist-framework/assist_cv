#include <assist/opencv/task/filter/OpenCVApplyMaskFilter.h>

namespace assist::opencv::filter {

int OpenCVApplyMaskFilterClass = core::RegisterObject("OpenCVApplyMaskFilter")
.add_task<OpenCVApplyMaskFilter>();

}
