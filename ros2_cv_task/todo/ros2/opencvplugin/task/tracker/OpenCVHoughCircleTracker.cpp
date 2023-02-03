#include <opencvplugin/tracker/OpenCVHoughCircleTracker.h>

namespace ros2::opencvplugin::tracker {

int OpenCVHoughCircleTrackerClass = flow::RegisterObject("OpenCVHoughCircleTracker")
.add<OpenCVHoughCircleTracker>();

}
