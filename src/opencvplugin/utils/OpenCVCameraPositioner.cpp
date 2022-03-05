#include <opencvplugin/utils/OpenCVCameraPositioner.h>
#include <sofa/core/ObjectFactory.h>

namespace sofa {

namespace opencvplugin {

namespace viewer {

SOFA_DECL_CLASS(OpenCVCameraPositioner)
int OpenCVCameraPositionerClass = core::RegisterObject("OpenCVCameraPositioner")
.add<OpenCVCameraPositioner>();

}

}

}
