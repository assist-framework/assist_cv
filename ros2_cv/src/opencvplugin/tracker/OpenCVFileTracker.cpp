#include <opencvplugin/tracker/OpenCVFileTracker.h>

namespace ros2::opencvplugin::tracker {

int OpenCVFileTrackerClass = flow::RegisterObject("OpenCVFileTracker")
.add<OpenCVFileTracker>();

}
