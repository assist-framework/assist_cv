#include <opencv/tracker/OpenCVNoiseTracker.h>

namespace assist::opencv::tracker {

int OpenCVNoiseTrackerClass = core::RegisterObject("OpenCVNoiseTracker")
.add<OpenCVNoiseTracker>();

}
