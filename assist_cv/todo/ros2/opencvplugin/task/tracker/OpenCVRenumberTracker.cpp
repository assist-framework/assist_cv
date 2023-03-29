#include <opencv/tracker/OpenCVRenumberTracker.h>

namespace assist::opencv::tracker {

int OpenCVRenumberTrackerClass = core::RegisterObject("OpenCVRenumberTracker")
.add<OpenCVRenumberTracker>();

}
