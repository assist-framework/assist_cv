#include <assist/core/ObjectFactory.h>
#include <assist/opencv/task/tracker/ComputeTransformation.h>
#include <assist/image/data/ImageFactory.h>

namespace assist::opencv::computeTransformation  {

int OpenCVComputeTransformation= core::ObjectFactory::RegisterObject()
.add<ComputeTransformation>(R"(* The `ComputeTransformation` node captures base and target poses to compute
    * a homogeneous transformation matrix for hand-eye calibration. It can operate
    * in automatic mode, periodically checking pose stability, or in button-triggered
    * mode. The node outputs the computed transformation matrix and supports
    * manual triggering of the hand-eye calibration procedure.)"
);

}
