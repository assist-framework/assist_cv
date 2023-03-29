#include <opencv/tracker/OpenCVClusterTracker.h>

namespace assist::opencv::tracker {

int OpenCVClusterTrackerClass = core::RegisterObject("OpenCVClusterTracker")
.add<OpenCVClusterTracker>();

}
