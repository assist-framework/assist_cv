#include <opencv/filter/OpenCVMaskFilter.h>

namespace assist::opencv::filter {

int OpenCVImageMaskFilterClass = core::RegisterObject("OpenCVImageMaskFilter")
.add<OpenCVImageMaskFilter>();

}
