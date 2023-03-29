#include <opencv/tracker/OpenCVOpticalFlowTracker_LucasKanade.h>

namespace assist::opencv::tracker {

int OpenCVOpticalFlowTracker_LKClass = core::RegisterObject("OpenCVOpticalFlowTracker_LucasKanade")
.add<OpenCVOpticalFlowTracker_LK>();

//int OpenCVOpticalFlowTracker_LucasKanade2Class = core::RegisterObject("OpenCVOpticalFlowTracker_LucasKanade2")
//.add<OpenCVOpticalFlowTracker_LucasKanade2>();

}
