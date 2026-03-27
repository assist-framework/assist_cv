#include "OpenCVStereoCalibrator.h"
#include <assist/core/ObjectFactory.h>

namespace assist::opencv::calibration {

int OpenCVStereoCalibratorClass = core::ObjectFactory::RegisterObject()
.add<OpenCVStereoCalibrator>(R"(* The `OpenCVStereoCalibrator` node performs stereo calibration between two cameras.
     * It takes 3D object points and corresponding 2D points from both cameras, along
     * with intrinsic and distortion parameters. It computes the relative pose (R, T),
     * the fundamental matrix, and the essential matrix, making the data available for
     * downstream stereo vision processing within the task graph.)"
);

}
