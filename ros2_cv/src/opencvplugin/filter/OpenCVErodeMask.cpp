#include <opencvplugin/filter/OpenCVErodeMask.h>

namespace sofa {

namespace opencvplugin {

namespace filter {

SOFA_DECL_CLASS(OpenCVErodeMask)

int OpenCVErodeMaskClass = core::RegisterObject("OpenCVErodeMask : wraps openCV's erosion function")
.add<OpenCVErodeMask>();

}

}

}
