#include <opencvplugin/filter/OpenCVScalingFilter.h>

namespace sofa {

namespace opencvplugin {

namespace filter {

SOFA_DECL_CLASS(OpenCVScalingFilter)

int OpenCVScalingFilterClass = core::RegisterObject("OpenCVScalingFilter scale up/down an image")
.add<OpenCVScalingFilter>();

}

}

}
