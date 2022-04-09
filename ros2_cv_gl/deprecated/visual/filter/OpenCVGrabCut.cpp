#include <opencvplugin/filter/OpenCVGrabCut.h>

namespace sofa {

namespace opencvplugin {

namespace filter {

SOFA_DECL_CLASS(OpenCVGrabCut)

int OpenCVGrabCutClass = core::RegisterObject("OpenCVGrabCut wrapper as a sofa component")
.add<OpenCVGrabCut>();

}

}

}
