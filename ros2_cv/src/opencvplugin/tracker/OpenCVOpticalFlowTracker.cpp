#include <opencvplugin/tracker/OpenCVOpticalFlowTracker.h>

namespace ros2::opencvplugin::tracker {

int OpenCVOpticalFlowTrackerClass = flow::RegisterObject("OpenCVOpticalFlowTracker : input data must be")
.add<OpenCVOpticalFlowTracker>();

//int OpenCVOpticalFlowTracker2Class = flow::RegisterObject("OpenCVOpticalFlowTracker2")
//.add<OpenCVOpticalFlowTracker2>();

}
