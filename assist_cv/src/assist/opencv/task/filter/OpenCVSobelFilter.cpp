#include <assist/opencv/task/filter/OpenCVSobelFilter.h>

namespace assist::opencv {

int OpenCVSobelFilterClass = core::RegisterObject("OpenCVSobelFilter : OpenCV's sobel filter wrapper")
.add_task<OpenCVSobelFilter>();

}
