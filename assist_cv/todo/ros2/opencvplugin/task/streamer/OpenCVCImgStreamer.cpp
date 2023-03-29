#include <opencv/streamer/OpenCVCImgStreamer.inl>
#include <assist/core/ObjectFactory.h>

namespace assist::opencv::streamer {

#ifdef NOT_COMPILING
SOFA_DECL_CLASS(OpenCVCImgStreamer)

int OpenCVCImgStreamerClass = core::RegisterObject("OpenCVCImgStreamer")
.add<OpenCVCImgStreamer>();
#endif

}
