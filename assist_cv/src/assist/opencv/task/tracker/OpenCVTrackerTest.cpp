#include <assist/core/ObjectFactory.h>
#include <assist/opencv/task/tracker/OpenCVTrackerTest.h>
#include <assist/image/data/ImageFactory.h>

namespace assist::opencv::LiverMarkerTracker  {

int OpenCVOpenCVTrackerTest= core::RegisterObject("OpenCVTrackerTest")
.add_task<OpenCVTrackerTest>();

}
