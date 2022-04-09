#include <opencvplugin/filter/OpenCVMaskFilter.h>

namespace sofa {

namespace opencvplugin {

namespace filter {

SOFA_DECL_CLASS(OpenCVImageMaskFilter)

int OpenCVImageMaskFilterClass = core::RegisterObject("OpenCVImageMaskFilter")
.add<OpenCVImageMaskFilter>();

}

}

}
