#include <opencvplugin/filter/OpenCVSharpeningFilter.h>

namespace sofa {

namespace opencvplugin {

namespace filter {

SOFA_DECL_CLASS(OpenCVSharpeningFilter)

int OpenCVSharpeningFilterClass = core::RegisterObject("OpenCVSharpeningFilter")
.add<OpenCVSharpeningFilter>();

}

}

}
