#include <opencvplugin/tracker/OpenCVThresholdTracker.h>

namespace ros2::opencvplugin::tracker {

int OpenCVThresholdTrackerClass = flow::RegisterObject("OpenCVThresholdTracker")
.add<OpenCVThresholdTracker>();

}
