#include <assist/core/ObjectFactory.h>
#include <assist/opencv/task/streamer/OpenCVImageStreamer.h>

namespace assist::opencv::streamer  {

int OpenCVOpenCVImageStreamer= core::RegisterObject("OpenCVImageStreamer")
.add_task<OpenCVImageStreamer>();
}
