#include <opencvplugin/streamer/OpenCVVideoStreamer.inl>
#include <sofa/core/ObjectFactory.h>

namespace sofa {

namespace opencvplugin {

namespace streamer {

SOFA_DECL_CLASS(OpenCVVideoStreamer)

int OpenCVVideoStreamerClass = core::RegisterObject("OpenCVVideoStreamer")
.add<OpenCVVideoStreamer>();

}

}

}
