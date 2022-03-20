#include <opencvplugin/utils/OpenCVContourDraw.inl>
#include <sofa/core/ObjectFactory.h>

namespace sofa {

namespace opencvplugin {

namespace utils {

SOFA_DECL_CLASS(OpenCVContourDraw)
int OpenCVContourDrawClass = core::RegisterObject("OpenCVContourDraw")
.add<OpenCVContourDraw>();

}

}

}
