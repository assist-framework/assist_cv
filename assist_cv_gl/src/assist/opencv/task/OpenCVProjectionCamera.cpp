#include <assist/opencv/task/OpenCVProjectionCamera.h>
#include <assist/core/ObjectFactory.h>

namespace assist::opencv {

int OpenCVProjectionCameraClass = core::RegisterObject("OpenCVProjectionCamera")
.add_task<OpenCVProjectionCamera>();

}

