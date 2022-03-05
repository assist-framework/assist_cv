#include <opencvplugin/tracker/OpenCVFileTracker.h>

namespace sofa {

namespace opencvplugin {

namespace tracker {

SOFA_DECL_CLASS(OpenCVFileTracker) ;
int OpenCVFileTrackerClass = core::RegisterObject("OpenCVFileTracker")
.add<OpenCVFileTracker>();

}

}

}
