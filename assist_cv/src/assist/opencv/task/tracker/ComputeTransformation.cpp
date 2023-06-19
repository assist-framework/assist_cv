#include <assist/core/ObjectFactory.h>
#include <assist/opencv/task/tracker/ComputeTransformation.h>
#include <assist/image/data/ImageFactory.h>

namespace assist::opencv::computeTransformation  {

int OpenCVComputeTransformation= core::RegisterObject("ComputeTransformation")
.add_task<computeTransformation>();

}
