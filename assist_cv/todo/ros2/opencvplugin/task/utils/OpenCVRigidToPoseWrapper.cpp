#include <assist/core/ObjectFactory.h>
#include <opencv/utils/OpenCVRigidToPoseWrapper.h>

namespace assist::opencv::utils {

int OpenCVRigidToPoseWrapperClass = core::RegisterObject("OpenCVRigidToPoseWrapper")
.add<OpenCVRigidToPoseWrapper>();

}
