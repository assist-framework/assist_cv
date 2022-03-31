#include <ros2/flow/ObjectFactory.h>
#include <opencvplugin/utils/OpenCVRigidToPoseWrapper.h>

namespace ros2::opencvplugin::utils {

int OpenCVRigidToPoseWrapperClass = flow::RegisterObject("OpenCVRigidToPoseWrapper")
.add<OpenCVRigidToPoseWrapper>();

}
