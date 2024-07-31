#include <assist/core/ObjectFactory.h>
#include <assist/opencv/task/tracker/OpenCVHoughCircleTracker.h>
#include <assist/image/data/ImageFactory.h>

namespace assist::opencv::LiverMarkerTracker  {

int OpenCVHoughCircleTrackerClass= core::RegisterObject("OpenCVHoughCircleTracker")
.add_task<OpenCVHoughCircleTracker>();

}
