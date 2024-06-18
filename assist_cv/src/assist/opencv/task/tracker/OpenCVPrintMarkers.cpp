#include <assist/core/ObjectFactory.h>
#include <assist/opencv/task/tracker/OpenCVPrintMarkers.h>
#include <assist/image/data/ImageFactory.h>

namespace assist::opencv::LiverMarkerTracker  {

int OpenCVOpenCVPrintMarkers= core::RegisterObject("OpenCVPrintMarkers")
.add_task<OpenCVPrintMarkers>();

}
