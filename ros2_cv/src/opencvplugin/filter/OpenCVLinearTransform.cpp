#include <opencvplugin/filter/OpenCVLinearTransform.h>

namespace sofa {

namespace opencvplugin {

namespace filter {

SOFA_DECL_CLASS(OpenCVLinearTransform)

int OpenCVLinearTransformClass = core::RegisterObject("OpenCVLinearTransform : Apply linear transform to image (adjust bightness and contrast)")
.add<OpenCVLinearTransform>();

}

}

}
