#include <assist/core/ObjectFactory.h>
#include <assist/opencv/task/streamer/OpenCVVideoStreamer.h>
#include <assist/image/data/ImageFactory.h>

namespace assist::opencv::streamer  {

int OpenCVVideoStreamerClass= core::RegisterObject("OpenCVVideoStreamer")
.add_task<OpenCVVideoStreamer>();
}
