#include <assist/core/ObjectFactory.h>
#include <assist/opencv/task/tracker/ArucoDetection.h>

namespace assist::opencv::aruco  {

int OpenCVArucoDetection= core::RegisterObject("OpenCVArucoDetection")
.add_task<ArucoDetection>();


}
