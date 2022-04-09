#include <sofa/core/ObjectFactory.h>
#include <opencvplugin/utils/OpenCVRigidToPoseWrapper.h>

namespace sofa {

namespace opencvplugin {

namespace utils {

SOFA_DECL_CLASS(OpenCVRigidToPoseWrapper)
int OpenCVRigidToPoseWrapperClass = core::RegisterObject("OpenCVRigidToPoseWrapper").add<OpenCVRigidToPoseWrapper>();

}  // namespace utils

}  // namespace opencvplugin

}  // namespace sofa
