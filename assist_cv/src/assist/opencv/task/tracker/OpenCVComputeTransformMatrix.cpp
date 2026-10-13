#include <assist/core/ObjectFactory.h>
#include <assist/opencv/task/tracker/OpenCVComputeTransformMatrix.h>
#include <assist/image/data/ImageFactory.h>

namespace assist::opencv::LiverMarkerTracker  {

int OpenCVOpenCVComputeTransformMatrix= core::ObjectFactory::RegisterObject()
.add<OpenCVComputeTransformMatrix>();

}
