#include <assist/core/ObjectFactory.h>
#include <assist/opencv/task/tracker/OpenCVComputeTransformMatrix2D2D.h>
#include <assist/image/data/ImageFactory.h>

namespace assist::opencv::LiverMarkerTracker  {

int OpenCVOpenCVComputeTransformMatrix2D2D= core::ObjectFactory::RegisterObject()
.add<OpenCVComputeTransformMatrix2D2D>();

}
