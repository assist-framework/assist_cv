#include <assist/core/ObjectFactory.h>
#include <assist/opencv/task/tracker/OpenCVTrackerTest.h>
#include <assist/image/data/ImageFactory.h>

namespace assist::opencv::LiverMarkerTracker  {

int OpenCVTrackerTestClass= core::ObjectFactory::RegisterObject()
.add<OpenCVTrackerTest>();

}
