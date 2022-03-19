#include <opencvplugin/tracker/OpenCVBlobTracker.h>

namespace sofa {

namespace opencvplugin {

namespace tracker {

SOFA_DECL_CLASS(OpenCVBlobTracker)

int OpenCVBlobTrackerClass = core::RegisterObject("OpenCVBlobTracker")
.add<OpenCVBlobTracker>();

}

}

}

