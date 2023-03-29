#include <opencv/tracker/OpenCVHoughCircleTracker.h>

namespace assist::opencv::tracker {

int OpenCVHoughCircleTrackerClass = core::RegisterObject("OpenCVHoughCircleTracker")
.add<OpenCVHoughCircleTracker>();

}
