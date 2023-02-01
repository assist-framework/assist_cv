#include <opencvplugin/streamer/OpenCVVideoStreamer.inl>
#include <ros2/flow/ObjectFactory.h>

namespace ros2::opencvplugin::streamer {

int OpenCVVideoStreamerClass = flow::RegisterObject("OpenCVVideoStreamer")
.add<OpenCVVideoStreamer>();

}
