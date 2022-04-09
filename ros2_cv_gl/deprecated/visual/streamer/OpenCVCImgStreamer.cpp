#include <opencvplugin/streamer/OpenCVCImgStreamer.inl>
#include <sofa/core/ObjectFactory.h>

namespace sofa {

namespace opencvplugin {

namespace streamer {

#ifdef NOT_COMPILING
SOFA_DECL_CLASS(OpenCVCImgStreamer)

int OpenCVCImgStreamerClass = core::RegisterObject("OpenCVCImgStreamer")
.add<OpenCVCImgStreamer>();
#endif

}

}

}
