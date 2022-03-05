#include <opencvplugin/filter/OpenCVThresholdFilter.h>

namespace sofa {

namespace opencvplugin {

namespace filter {

SOFA_DECL_CLASS(OpenCVThresholdFilter)

int OpenCVThresholdFilterClass = core::RegisterObject("OpenCVThresholdFilter : binarizes image")
.add<OpenCVThresholdFilter>();

}

}

}
