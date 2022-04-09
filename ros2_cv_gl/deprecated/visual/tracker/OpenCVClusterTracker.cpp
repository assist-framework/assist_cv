#include <opencvplugin/tracker/OpenCVClusterTracker.h>

namespace sofa {

namespace opencvplugin {

namespace tracker {

SOFA_DECL_CLASS(OpenCVClusterTracker)

int OpenCVClusterTrackerClass = core::RegisterObject("OpenCVClusterTracker")
.add<OpenCVClusterTracker>();

}

}

}
