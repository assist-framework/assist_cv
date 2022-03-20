#include <opencvplugin/filter/OpenCVCannyFilter.h>

namespace sofa {

namespace opencvplugin {

namespace filter {

SOFA_DECL_CLASS(OpenCVCannyFilter)

int OpenCVCannyFilterClass = core::RegisterObject("OpenCVCannyFilter : wraps openCV's Canny edge detector")
.add<OpenCVCannyFilter>();

}

}

}
