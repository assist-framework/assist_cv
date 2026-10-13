#include <assist/opencv/task/filter/OpenCVGaussianFilter.h>

namespace assist::opencv::filter {

int OpenCVGaussianFilterClass = core::ObjectFactory::RegisterObject()
.add<OpenCVGaussianFilter>();

}
