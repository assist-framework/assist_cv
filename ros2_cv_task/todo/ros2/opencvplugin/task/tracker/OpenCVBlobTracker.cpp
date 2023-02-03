#include <opencvplugin/tracker/OpenCVBlobTracker.h>

namespace ros2::opencvplugin::tracker {

int OpenCVBlobTrackerClass = flow::RegisterObject("OpenCVBlobTracker")
.add<OpenCVBlobTracker>();

}
