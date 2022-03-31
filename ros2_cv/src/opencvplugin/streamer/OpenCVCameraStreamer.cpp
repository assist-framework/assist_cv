#include <opencvplugin/streamer/OpenCVCameraStreamer.h>
#include <ros2/flow/ObjectFactory.h>

namespace ros2::opencvplugin::streamer {

int OpenCVCameraStreamerClass = flow::RegisterObject("OpenCVCameraStreamer")
.add<OpenCVCameraStreamer>();

}
