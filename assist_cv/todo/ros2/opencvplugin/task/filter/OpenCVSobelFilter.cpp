#include <opencv/filter/OpenCVSobelFilter.h>

namespace assist::opencv::filter {

int OpenCVSobelFilterClass = core::RegisterObject("OpenCVSobelFilter : OpenCV's sobel filter wrapper")
.add<OpenCVSobelFilter>();

}
