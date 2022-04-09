#include <opencvplugin/filter/OpenCVFilter2D.h>

namespace sofa {

namespace opencvplugin {

namespace filter {

SOFA_DECL_CLASS(OpenCVFilter2D)

int OpenCVFilter2DClass = core::RegisterObject("OpenCVFilter2D : OpenCV's custom made signal augmenting convolution operator")
.add<OpenCVFilter2D>();

}

}

}
