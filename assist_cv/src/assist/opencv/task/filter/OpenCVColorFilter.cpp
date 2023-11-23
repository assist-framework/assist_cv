#include <assist/opencv/task/filter/OpenCVColorFilter.h>

namespace assist::opencv {

int OpenCVColorFilterClass = core::RegisterObject("OpenCVColorFilter : filters colors in a predfined RGB range")
.add_task<OpenCVColorFilter>();

}
