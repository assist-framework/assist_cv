#include <opencvplugin/filter/OpenCVUpdateFilter.h>

namespace sofa {

namespace opencvplugin {

namespace filter {

SOFA_DECL_CLASS(OpenCVUpdateFilter)

int OpenCVUpdateFilterClass = core::RegisterObject("OpenCVUpdateFilter")
.add<OpenCVUpdateFilter>();

}

}

}
