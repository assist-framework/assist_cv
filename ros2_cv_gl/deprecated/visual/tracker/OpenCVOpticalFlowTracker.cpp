#include <opencvplugin/tracker/OpenCVOpticalFlowTracker.h>

namespace sofa {

namespace opencvplugin {

namespace tracker {

SOFA_DECL_CLASS(OpenCVOpticalFlowTracker)

int OpenCVOpticalFlowTrackerClass = core::RegisterObject("OpenCVOpticalFlowTracker : input data must be")
.add<OpenCVOpticalFlowTracker>();

//SOFA_DECL_CLASS(OpenCVOpticalFlowTracker2)

//int OpenCVOpticalFlowTracker2Class = core::RegisterObject("OpenCVOpticalFlowTracker2")
//.add<OpenCVOpticalFlowTracker2>();

}

}

}
