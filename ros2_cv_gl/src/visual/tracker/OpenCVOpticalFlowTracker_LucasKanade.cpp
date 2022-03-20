#include <opencvplugin/tracker/OpenCVOpticalFlowTracker_LucasKanade.h>

namespace sofa {

namespace opencvplugin {

namespace tracker {


SOFA_DECL_CLASS(OpenCVOpticalFlowTracker_LK)

int OpenCVOpticalFlowTracker_LKClass = core::RegisterObject("OpenCVOpticalFlowTracker_LucasKanade")
.add<OpenCVOpticalFlowTracker_LK>();

//SOFA_DECL_CLASS(OpenCVOpticalFlowTracker_LucasKanade2)

//int OpenCVOpticalFlowTracker_LucasKanade2Class = core::RegisterObject("OpenCVOpticalFlowTracker_LucasKanade2")
//.add<OpenCVOpticalFlowTracker_LucasKanade2>();

}

}

}
