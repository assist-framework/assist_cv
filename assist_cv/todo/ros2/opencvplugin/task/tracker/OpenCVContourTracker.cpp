#include <opencv/tracker/OpenCVContourTracker.h>

namespace assist::opencv::tracker {

int OpenCVContourTrackerClass = core::RegisterObject("OpenCVContourTracker")
.add<OpenCVContourTracker>();

}
