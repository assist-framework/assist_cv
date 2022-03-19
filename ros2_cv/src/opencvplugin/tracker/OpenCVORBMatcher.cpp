#include <opencvplugin/tracker/OpenCVORBMatcher.h>

namespace sofa {

namespace opencvplugin {

namespace tracker {

SOFA_DECL_CLASS(OpenCVORBMatcher)

int OpenCVORBMatcherClass = core::RegisterObject("OpenCVORBMatcher : feature selection (if undefined) is done in a cv_window")
.add<OpenCVORBMatcher>();

SOFA_DECL_CLASS(OpenCVORBMatcher2)

int OpenCVORBMatcher2Class = core::RegisterObject("OpenCVORBMatcher2")
.add<OpenCVORBMatcher2>();

}

}

}
