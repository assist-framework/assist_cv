#include <opencvplugin/streamer/OpenCVOpenGlStreamer.h>
#include <qmath.h>
#include <sofa/core/ObjectFactory.h>



namespace sofa {

namespace opencvplugin {

namespace streamer {

#ifdef NOT_COMPILING
SOFA_DECL_CLASS(OpenCVOpenGlStreamer)

int OpenCVOpenGlStreamerClass  = core::RegisterObject("OpenCVOpenGlStreamer")
.add<OpenCVOpenGlStreamer>();
#endif

}

}

}
