#include <ros2/flow/ObjectFactory.h>
#include <opencvplugin/utils/OpenCVPoseToRigidWrapper.h>

namespace ros2::opencvplugin::utils {

int OpenCVPoseToRigidWrapperClass = flow::RegisterObject("OpenCVPoseToRigidWrapper")
.add<OpenCVPoseToRigidWrapper>();

}
