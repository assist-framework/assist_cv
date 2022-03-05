#include <opencvplugin/tracker/OpenCVNoiseTracker.h>

namespace sofa {

namespace opencvplugin {

namespace tracker {

SOFA_DECL_CLASS(OpenCVNoiseTracker)

int OpenCVNoiseTrackerClass = core::RegisterObject("OpenCVNoiseTracker")
.add<OpenCVNoiseTracker>();

}

}

}
