#include "OpenCVPngStreamer.inl"
#include <assist/core/ObjectFactory.h>

namespace assist::opencv::streamer {

int OpenCVPngStreamerClass = core::RegisterObject("OpenCVPngStreamer")
.add<OpenCVPngStreamer>();

}
