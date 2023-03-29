#include <opencv/filter/OpenCVFilter2D.h>

namespace assist::opencv::filter {

int OpenCVFilter2DClass = core::RegisterObject("OpenCVFilter2D : OpenCV's custom made signal augmenting convolution operator")
.add<OpenCVFilter2D>();

}
