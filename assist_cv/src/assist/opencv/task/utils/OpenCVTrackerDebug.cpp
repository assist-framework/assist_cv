#include <assist/opencv/task/utils/OpenCVTrackerDebug.h>

namespace assist::opencv {

int OpenCVTrackerDebugClass = core::RegisterObject("OpenCVTrackerDebug")
.add_task< OpenCVTrackerDebug >();

}
