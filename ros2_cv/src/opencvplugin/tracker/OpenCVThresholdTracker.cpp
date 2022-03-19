#include <opencvplugin/tracker/OpenCVThresholdTracker.h>
namespace sofa {

namespace opencvplugin {

namespace tracker {

SOFA_DECL_CLASS(OpenCVThresholdTracker)

int OpenCVThresholdTrackerClass = core::RegisterObject("OpenCVThresholdTracker")
.add<OpenCVThresholdTracker>();

}

}

}
