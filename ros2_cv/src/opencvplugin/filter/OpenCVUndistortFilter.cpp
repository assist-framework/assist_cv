#include <opencvplugin/filter/OpenCVUndistortFilter.h>

namespace sofa {

namespace opencvplugin {


namespace filter {

SOFA_DECL_CLASS(OpenCVUndistortFilter)

int OpenCVUndistortFilterClass = core::RegisterObject("OpenCVUndistortFilter")
        .add<OpenCVUndistortFilter>();

}

}

}
