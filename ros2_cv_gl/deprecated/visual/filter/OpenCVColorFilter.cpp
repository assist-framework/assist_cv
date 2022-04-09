#include <opencvplugin/filter/OpenCVColorFilter.h>

namespace sofa {

namespace opencvplugin {

namespace filter {

SOFA_DECL_CLASS(OpenCVColorFilter)

int OpenCVColorFilterClass = core::RegisterObject("OpenCVColorFilter : filters colors in a predfined RGB range")
.add<OpenCVColorFilter>();

}

}

}
