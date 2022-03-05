#include <sofa/core/ObjectFactory.h>
#include "OpenCVHandEyeCalibration.h"

namespace sofa {

namespace opencvplugin {

namespace utils {

SOFA_DECL_CLASS(OpenCVHandEyeCalibration)
int OpenCVHandEyeCalibrationClass = core::RegisterObject("OpenCVHandEyeCalibration").add<OpenCVHandEyeCalibration>();

}  // namespace utils

}  // namespace opencvplugin

}  // namespace sofa
