#include <opencvplugin/streamer/OpenCVCameraStreamer.h>
#include <sofa/core/ObjectFactory.h>

namespace sofa {

namespace opencvplugin {

namespace streamer {

SOFA_DECL_CLASS(OpenCVCameraStreamer)

int OpenCVCameraStreamerClass = core::RegisterObject("OpenCVCameraStreamer")
.add<OpenCVCameraStreamer>();

}

}

}
