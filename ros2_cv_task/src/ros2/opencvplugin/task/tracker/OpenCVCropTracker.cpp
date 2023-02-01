#include <opencvplugin/tracker/OpenCVCropTracker.h>

namespace ros2::opencvplugin::tracker {

int OpenCVCropTrackerClass = flow::RegisterObject("OpenCVCropTracker")
.add<OpenCVCropTracker>();

}
