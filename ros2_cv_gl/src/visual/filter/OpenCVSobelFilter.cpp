#include <opencvplugin/filter/OpenCVSobelFilter.h>

namespace sofa {

namespace opencvplugin {

namespace filter {

SOFA_DECL_CLASS(OpenCVSobelFilter)

int OpenCVSobelFilterClass = core::RegisterObject("OpenCVSobelFilter : OpenCV's sobel filter wrapper")
.add<OpenCVSobelFilter>();

}

}

}
