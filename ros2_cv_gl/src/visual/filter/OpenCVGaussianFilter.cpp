#include <opencvplugin/filter/OpenCVGaussianFilter.h>
namespace sofa {

namespace opencvplugin {

namespace filter {

SOFA_DECL_CLASS(OpenCVGaussianFilter)

int OpenCVGaussianFilterClass = core::RegisterObject("OpenCVGaussianFilter : OpenCV's gaussian blur wrapper")
.add<OpenCVGaussianFilter>();

}

}

}
