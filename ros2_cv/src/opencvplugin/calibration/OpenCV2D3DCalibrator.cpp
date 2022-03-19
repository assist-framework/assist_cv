#include "OpenCV2D3DCalibrator.h"
#include <sofa/core/ObjectFactory.h>

namespace sofa {

namespace opencvplugin {

namespace utils {

SOFA_DECL_CLASS(OpenCV2D3DCalibrator)

int OpenCV2D3DCalibratorClass = core::RegisterObject("OpenCV2D3DCalibrator")
.add<OpenCV2D3DCalibrator>();

}

}

}
