#include <opencv/filter/OpenCVPointMaskFilter.h>

namespace assist::opencv::filter {

int OpenCVPointMaskFilterClass = core::RegisterObject("OpenCVPointMaskFilter")
.add<OpenCVPointMaskFilter>();

}
