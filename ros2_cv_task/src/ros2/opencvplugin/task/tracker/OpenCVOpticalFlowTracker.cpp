#include <ros2/opencvplugin/task/tracker/OpenCVOpticalFlowTracker.h>
#include <ros2/flow/model/DataNode.h>

namespace ros2::opencvplugin {

int OpenCVOpticalFlowTrackerClass = flow::RegisterObject("OpenCVOpticalFlowTracker")
.add<OpenCVOpticalFlowTracker >();

}
