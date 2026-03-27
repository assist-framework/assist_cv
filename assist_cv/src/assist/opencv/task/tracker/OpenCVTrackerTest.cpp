#include <assist/core/ObjectFactory.h>
#include <assist/opencv/task/tracker/OpenCVTrackerTest.h>
#include <assist/image/data/ImageFactory.h>

namespace assist::opencv::LiverMarkerTracker  {

int OpenCVTrackerTestClass= core::ObjectFactory::RegisterObject()
.add<OpenCVTrackerTest>(R"(* The OpenCVTrackerTest node simulates and/or overlays moving markers onto an image.
* It accepts an optional input image and produces an output OpenCV image with
* drawn markers. If no input image is connected it will create a blank image using
* configured image size. Marker count, size, speed, travel distance and intensity are
* configurable via parameters. The node reacts to a scheduler real-time event and
* to task validation events to update marker positions and render them each tick. *)");

}
