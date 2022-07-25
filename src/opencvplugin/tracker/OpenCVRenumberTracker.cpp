#include <opencvplugin/tracker/OpenCVRenumberTracker.h>

namespace ros2::opencvplugin::tracker {

int OpenCVRenumberTrackerClass = flow::RegisterObject("OpenCVRenumberTracker")
.add<OpenCVRenumberTracker>();

}
