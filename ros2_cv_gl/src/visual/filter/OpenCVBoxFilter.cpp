#include <opencvplugin/filter/OpenCVBoxFilter.h>
namespace sofa {

namespace opencvplugin {

namespace filter {

SOFA_DECL_CLASS(OpenCVBoxFilter)

int OpenCVBoxFilterClass = core::RegisterObject("OpenCVBoxFilter")
.add<OpenCVBoxFilter>();

}

}

}
