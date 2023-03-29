#include <opencv/streamer/OpenCVCameraStreamer.h>
#include <assist/core/ObjectFactory.h>

namespace assist::opencv::streamer {

int OpenCVCameraStreamerClass = core::RegisterObject("OpenCVCameraStreamer")
.add<OpenCVCameraStreamer>();

}
