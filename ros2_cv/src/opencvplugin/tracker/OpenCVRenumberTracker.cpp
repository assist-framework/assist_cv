#include <opencvplugin/tracker/OpenCVRenumberTracker.h>

namespace sofa {

namespace opencvplugin {

namespace tracker {

SOFA_DECL_CLASS(OpenCVRenumberTracker)

int OpenCVRenumberTrackerClass = core::RegisterObject("OpenCVRenumberTracker")
.add<OpenCVRenumberTracker>();

}

}

}
