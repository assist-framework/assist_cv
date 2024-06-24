#include <assist/core/ObjectFactory.h>
#include <assist/opencv/task/streamer/OpenCVDICOMStreamer.h>
#include <assist/image/data/ImageFactory.h>

namespace assist::opencv::streamer  {

int OpenCVOpenCVDICOMStreamer= core::RegisterObject("OpenCVDICOMStreamer")
.add_task<OpenCVDICOMStreamer>();
}
