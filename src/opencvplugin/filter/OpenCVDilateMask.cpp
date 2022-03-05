#include <opencvplugin/filter/OpenCVDilateMask.h>

namespace sofa {

namespace opencvplugin {

namespace filter {

SOFA_DECL_CLASS(OpenCVDilateMask)

int OpenCVDilateMaskClass = core::RegisterObject("OpenCVDilateMask : wraps openCV's dilation function")
.add<OpenCVDilateMask>();

}

}

}
