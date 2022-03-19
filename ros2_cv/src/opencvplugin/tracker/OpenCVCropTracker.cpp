#include <opencvplugin/tracker/OpenCVCropTracker.h>

namespace sofa {

namespace opencvplugin {

namespace tracker {

SOFA_DECL_CLASS(OpenCVCropTracker)

int OpenCVCropTrackerClass = core::RegisterObject("OpenCVCropTracker")
.add<OpenCVCropTracker>();

}

}

}
