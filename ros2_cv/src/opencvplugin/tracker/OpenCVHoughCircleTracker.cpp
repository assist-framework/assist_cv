#include <opencvplugin/tracker/OpenCVHoughCircleTracker.h>

namespace sofa {

namespace opencvplugin {

namespace tracker {

SOFA_DECL_CLASS(OpenCVHoughCircleTracker)

int OpenCVHoughCircleTrackerClass = core::RegisterObject("OpenCVHoughCircleTracker")
.add<OpenCVHoughCircleTracker>();

}

}

}
