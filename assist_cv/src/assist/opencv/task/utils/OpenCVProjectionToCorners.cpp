#include <assist/opencv/task/utils/OpenCVProjectionToCorners.h>
#include <assist/core/ObjectFactory.h>

namespace assist::opencv {
int OpenCVProjectionToCornersClass = core::RegisterObject("OpenCVProjectionToCorners")
.add_task<OpenCVProjectionToCorners>();

}
