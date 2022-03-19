#include <opencvplugin/filter/OpenCVFlipper.h>

namespace sofa {

namespace opencvplugin {

namespace filter {

SOFA_DECL_CLASS(OpenCVFlipper)

int OpenCVFlipperClass = core::RegisterObject("OpenCVFlipper : wraps openCV's flip function")
.add<OpenCVFlipper>();

}

}

}
