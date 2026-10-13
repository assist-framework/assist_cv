#include <assist/opencv/task/utils/OpenCVTrackerDebug.h>
#include <assist/core/ObjectFactory.h>

namespace assist::opencv {

int OpenCVTrackerDebugClass = core::ObjectFactory::RegisterObject()
.add<OpenCVTrackerDebug>();

}
