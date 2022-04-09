#include <opencvplugin/tracker/OpenCVPatchMatch.h>

namespace sofa {

namespace opencvplugin {

namespace tracker {

SOFA_DECL_CLASS(OpenCVPatchMatch)

int OpenCVPatchMatchClass = core::RegisterObject("OpenCVPatchMatch is a wrapping of openCV's template matching method")
.add<OpenCVPatchMatch>();

}

}

}

