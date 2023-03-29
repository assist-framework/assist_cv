#include <opencv/tracker/OpenCVBlobTracker.h>

namespace assist::opencv::tracker {

int OpenCVBlobTrackerClass = core::RegisterObject("OpenCVBlobTracker")
.add<OpenCVBlobTracker>();

}
