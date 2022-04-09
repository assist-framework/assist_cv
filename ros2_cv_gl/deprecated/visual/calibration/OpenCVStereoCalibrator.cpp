#include "OpenCVStereoCalibrator.h"
#include <sofa/core/ObjectFactory.h>

namespace sofa {

namespace opencvplugin {

namespace utils {

SOFA_DECL_CLASS(OpenCVStereoCalibrator)

int OpenCVStereoCalibratorClass = core::RegisterObject("OpenCVStereoCalibrator")
.add<OpenCVStereoCalibrator>();

}

}

}
