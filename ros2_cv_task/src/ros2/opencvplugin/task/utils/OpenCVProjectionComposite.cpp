#include <ros2/opencvplugin/task/utils/OpenCVProjectionComposite.h>
#include <ros2/flow/ObjectFactory.h>

namespace ros2::opencvplugin {

int OpenCVProjectionCompositeClass = flow::RegisterObject("OpenCVProjectionComposite")
.add< OpenCVProjectionComposite >();

}
