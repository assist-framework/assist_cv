#include <opencvplugin/filter/OpenCVDiffFilter.h>

namespace sofa {

namespace opencvplugin {

namespace filter {

SOFA_DECL_CLASS(OpenCVDiffFilter)

int OpenCVDiffFilterClass = core::RegisterObject("OpenCVDiffFilter : absolute difference between two images (openCV's absdiff)")
.add<OpenCVDiffFilter>();

}

}

}
