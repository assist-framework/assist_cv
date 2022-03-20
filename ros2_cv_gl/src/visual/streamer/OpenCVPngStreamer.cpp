#include "OpenCVPngStreamer.inl"
#include <sofa/core/ObjectFactory.h>

namespace sofa {

namespace opencvplugin {

namespace streamer {

SOFA_DECL_CLASS(OpenCVPngStreamer)

int OpenCVPngStreamerClass = core::RegisterObject("OpenCVPngStreamer")
.add<OpenCVPngStreamer>();

}

}

}
