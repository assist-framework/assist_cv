#include <assist/opencv/task/filter/OpenCVSobelFilter.h>

namespace assist::opencv::filter {

int OpenCVSobelFilterClass = core::RegisterObject("OpenCVSobelFilter : OpenCV's sobel filter wrapper")
.add_task<OpenCVSobelFilter>();

}
