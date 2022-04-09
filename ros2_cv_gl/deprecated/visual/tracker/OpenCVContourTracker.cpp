#include <opencvplugin/tracker/OpenCVContourTracker.h>
namespace sofa {

namespace opencvplugin {

namespace tracker {

SOFA_DECL_CLASS(OpenCVContourTracker)

int OpenCVContourTrackerClass = core::RegisterObject("OpenCVContourTracker")
.add<OpenCVContourTracker>();

}

}

}
