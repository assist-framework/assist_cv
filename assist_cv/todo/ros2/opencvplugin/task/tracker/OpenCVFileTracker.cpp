#include <opencv/tracker/OpenCVFileTracker.h>

namespace assist::opencv::tracker {

int OpenCVFileTrackerClass = core::RegisterObject("OpenCVFileTracker")
.add<OpenCVFileTracker>();

}
