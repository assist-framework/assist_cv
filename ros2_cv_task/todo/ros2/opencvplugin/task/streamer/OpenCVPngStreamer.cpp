#include "OpenCVPngStreamer.inl"
#include <ros2/flow/ObjectFactory.h>

namespace ros2::opencvplugin::streamer {

int OpenCVPngStreamerClass = flow::RegisterObject("OpenCVPngStreamer")
.add<OpenCVPngStreamer>();

}
