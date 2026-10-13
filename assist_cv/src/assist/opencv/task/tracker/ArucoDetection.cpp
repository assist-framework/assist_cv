#include <assist/core/ObjectFactory.h>
#include <assist/opencv/task/tracker/ArucoDetection.h>

namespace assist::opencv::aruco  {

int OpenCVArucoDetection= core::ObjectFactory::RegisterObject()
.add<ArucoDetection>();

}
