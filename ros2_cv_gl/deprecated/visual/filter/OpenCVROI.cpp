#include <opencvplugin/filter/OpenCVROI.h>

namespace sofa {

namespace opencvplugin {

namespace filter {

SOFA_DECL_CLASS(OpenCVROI)

int OpenCVROIClass = core::RegisterObject("OpenCVROI : compute mask from image")
        .add<OpenCVROI>();

}

}

}
