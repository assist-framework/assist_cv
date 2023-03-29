#include <assist/core/ObjectFactory.h>
#include <opencv/utils/OpenCVPoseToRigidWrapper.h>

namespace assist::opencv::utils {

int OpenCVPoseToRigidWrapperClass = core::RegisterObject("OpenCVPoseToRigidWrapper")
.add<OpenCVPoseToRigidWrapper>();

}
