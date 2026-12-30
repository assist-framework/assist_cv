#include "OpenCVCameraStreamer.h"
#include <assist/core/ObjectFactory.h>

namespace assist::opencv::streamer {

int OpenCVCameraStreamerClass = core::ObjectFactory::RegisterObject()
.add<OpenCVCameraStreamer>()
.add<OpenCVCameraStreamer_Optim>();

}
