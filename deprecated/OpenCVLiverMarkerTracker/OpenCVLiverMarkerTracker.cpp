#ifdef NOINPUT

#include <assist/core/ObjectFactory.h>
#include <assist/opencv/task/tracker/OpenCVLiverMarkerTracker.h>
#include <assist/image/data/ImageFactory.h>

namespace assist::opencv::LiverMarkerTracker  {

int OpenCVLiverMarkerTrackerClass= core::RegisterObject("OpenCVLiverMarkerTracker")
.add_task<OpenCVLiverMarkerTracker>();

}

#endif
