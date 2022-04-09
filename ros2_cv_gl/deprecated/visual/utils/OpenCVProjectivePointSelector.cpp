#include <opencvplugin/utils/OpenCVProjectivePointSelector.inl>
#include <sofa/core/ObjectFactory.h>

namespace sofa {

namespace opencvplugin {

namespace utils {

SOFA_DECL_CLASS(OpenCVProjectivePointSelector)
int OpenCVProjectivePointSelectorClass = core::RegisterObject("OpenCVProjectivePointSelector")
.add<OpenCVProjectivePointSelector>();

}

}

}
