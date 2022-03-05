#include <opencvplugin/filter/OpenCVMask.h>

namespace sofa {

namespace opencvplugin {

namespace filter {

SOFA_DECL_CLASS(OpenCVMask)

int OpenCVMaskClass = core::RegisterObject("OpenCVMask : compute mask from image")
.add<OpenCVMask>();

}

}

}
