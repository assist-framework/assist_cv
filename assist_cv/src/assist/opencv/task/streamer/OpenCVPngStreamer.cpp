#include <assist/core/ObjectFactory.h>
#include <assist/opencv/task/streamer/OpenCVPngStreamer.h>

namespace assist::opencv::streamer {

int OpenCVPngStreamerClass= core::RegisterObject("OpenCVPngStreamer")
.add_task<OpenCVPngStreamer>();
}

