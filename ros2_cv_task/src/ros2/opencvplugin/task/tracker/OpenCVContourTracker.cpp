#include <opencvplugin/tracker/OpenCVContourTracker.h>

namespace ros2::opencvplugin::tracker {

int OpenCVContourTrackerClass = flow::RegisterObject("OpenCVContourTracker")
.add<OpenCVContourTracker>();

}
