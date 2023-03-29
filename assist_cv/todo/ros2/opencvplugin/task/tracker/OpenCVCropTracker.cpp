#include <opencv/tracker/OpenCVCropTracker.h>

namespace assist::opencv::tracker {

int OpenCVCropTrackerClass = core::RegisterObject("OpenCVCropTracker")
.add<OpenCVCropTracker>();

}
