#include <opencvplugin/filter/OpenCVPointMaskFilter.h>

namespace sofa {

namespace opencvplugin {

namespace filter {

SOFA_DECL_CLASS(OpenCVPointMaskFilter)

int OpenCVPointMaskFilterClass = core::RegisterObject("OpenCVPointMaskFilter")
.add<OpenCVPointMaskFilter>();

}

}

}
