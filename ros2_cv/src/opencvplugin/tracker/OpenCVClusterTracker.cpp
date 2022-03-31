#include <opencvplugin/tracker/OpenCVClusterTracker.h>

namespace ros2::opencvplugin::tracker {

int OpenCVClusterTrackerClass = flow::RegisterObject("OpenCVClusterTracker")
.add<OpenCVClusterTracker>();

}
