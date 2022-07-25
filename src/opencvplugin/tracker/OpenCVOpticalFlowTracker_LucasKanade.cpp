#include <opencvplugin/tracker/OpenCVOpticalFlowTracker_LucasKanade.h>

namespace ros2::opencvplugin::tracker {

int OpenCVOpticalFlowTracker_LKClass = flow::RegisterObject("OpenCVOpticalFlowTracker_LucasKanade")
.add<OpenCVOpticalFlowTracker_LK>();

//int OpenCVOpticalFlowTracker_LucasKanade2Class = flow::RegisterObject("OpenCVOpticalFlowTracker_LucasKanade2")
//.add<OpenCVOpticalFlowTracker_LucasKanade2>();

}
