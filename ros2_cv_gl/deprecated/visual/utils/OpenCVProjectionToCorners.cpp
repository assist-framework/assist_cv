#include <opencvplugin/utils/OpenCVProjectionToCorners.h>
#include <sofa/core/ObjectFactory.h>

namespace sofa {

namespace opencvplugin {

namespace viewer {

SOFA_DECL_CLASS(OpenCVProjectionToCorners)
int OpenCVProjectionToCornersClass = core::RegisterObject("OpenCVProjectionToCorners")
.add<OpenCVProjectionToCorners>();

}

}

}
