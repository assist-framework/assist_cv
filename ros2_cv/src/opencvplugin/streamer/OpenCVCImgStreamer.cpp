#include <opencvplugin/streamer/OpenCVCImgStreamer.inl>
#include <ros2/flow/ObjectFactory.h>

namespace ros2::opencvplugin::streamer {

#ifdef NOT_COMPILING
SOFA_DECL_CLASS(OpenCVCImgStreamer)

int OpenCVCImgStreamerClass = flow::RegisterObject("OpenCVCImgStreamer")
.add<OpenCVCImgStreamer>();
#endif

}
