#include <opencvplugin/filter/OpenCVPaintFilter.h>

namespace sofa {

namespace opencvplugin {

namespace filter {

SOFA_DECL_CLASS(OpenCVPaintFilter)

int OpenCVPaintFilterClass = core::RegisterObject("OpenCVPaintFilter")
.add<OpenCVPaintFilter>();

}

}

}
