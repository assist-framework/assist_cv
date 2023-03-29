#include <opencv/filter/OpenCVGaussianFilter.h>

namespace assist::opencv::filter {

int OpenCVGaussianFilterClass = core::RegisterObject("OpenCVGaussianFilter : OpenCV's gaussian blur wrapper")
.add<OpenCVGaussianFilter>();

}
