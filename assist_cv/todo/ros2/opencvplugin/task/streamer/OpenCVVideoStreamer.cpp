#include <opencv/streamer/OpenCVVideoStreamer.inl>
#include <assist/core/ObjectFactory.h>

namespace assist::opencv::streamer {

int OpenCVVideoStreamerClass = core::RegisterObject("OpenCVVideoStreamer")
.add<OpenCVVideoStreamer>();

}
