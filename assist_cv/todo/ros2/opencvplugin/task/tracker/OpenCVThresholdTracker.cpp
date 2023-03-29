#include <opencv/tracker/OpenCVThresholdTracker.h>

namespace assist::opencv::tracker {

int OpenCVThresholdTrackerClass = core::RegisterObject("OpenCVThresholdTracker")
.add<OpenCVThresholdTracker>();

}
