#include <assist/opencv/task/utils/OpenCVTrackerDebug.h>
#include <assist/core/ObjectFactory.h>

namespace assist::opencv {

int OpenCVTrackerDebugClass = core::ObjectFactory::RegisterObject()
.add< OpenCVTrackerDebug >(R"(* The OpenCVTrackerDebug node visualizes tracked positions on an input image.
* It draws small blue circles at each position from a vector of 2D points.
* The node reacts to modifications of the input image or tracked positions, and
* also executes on task validation, producing an annotated OpenCVImageData output.)");

}
