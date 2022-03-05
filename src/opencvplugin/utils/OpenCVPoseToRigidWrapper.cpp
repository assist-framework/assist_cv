#include <sofa/core/ObjectFactory.h>
#include <opencvplugin/utils/OpenCVPoseToRigidWrapper.h>

namespace sofa {

namespace opencvplugin {

namespace utils {

SOFA_DECL_CLASS(OpenCVPoseToRigidWrapper)
int OpenCVPoseToRigidWrapperClass = core::RegisterObject("OpenCVPoseToRigidWrapper").add<OpenCVPoseToRigidWrapper>();

}  // namespace utils

}  // namespace opencvplugin

}  // namespace sofa
