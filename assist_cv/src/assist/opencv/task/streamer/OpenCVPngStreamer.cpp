#include <assist/core/ObjectFactory.h>
#include <assist/opencv/task/streamer/OpenCVPngStreamer.h>

namespace assist::opencv::streamer {

int OpenCVPngStreamerClass= core::ObjectFactory::RegisterObject()
.add<OpenCVPngStreamer>();
}

