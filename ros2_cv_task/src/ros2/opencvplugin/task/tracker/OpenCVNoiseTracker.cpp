#include <opencvplugin/tracker/OpenCVNoiseTracker.h>

namespace ros2::opencvplugin::tracker {

int OpenCVNoiseTrackerClass = flow::RegisterObject("OpenCVNoiseTracker")
.add<OpenCVNoiseTracker>();

}
