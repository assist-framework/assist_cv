#include <opencvplugin/streamer/OpenCVNetworkStreamer.h>
#include <sofa/core/ObjectFactory.h>

namespace sofa {

namespace opencvplugin {

namespace streamer {

SOFA_DECL_CLASS(OpenCVNetworkStreamer)

int OpenCVNetworkStreamerClass = core::RegisterObject("OpenCVNetworkStreamer")
.add<OpenCVNetworkStreamer>();

}

}

}
