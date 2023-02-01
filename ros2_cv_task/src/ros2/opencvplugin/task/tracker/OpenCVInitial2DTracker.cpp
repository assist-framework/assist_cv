#include <opencvplugin/tracker/OpenCVInitial2DTracker.h>

namespace ros2::opencvplugin::tracker {

int OpenCVInitial2DTrackerClass = flow::RegisterObject("OpenCVInitial2DTracker")
.add<OpenCVInitial2DTracker>();

}

