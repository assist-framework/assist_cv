#include <assist/core/ObjectFactory.h>
#include <assist/opencv/task/utils/OpenCV2D3DTriangulation.h>
#include <assist/image/data/ImageFactory.h>

namespace assist::opencv::utils  {

int OpenCV2D3DTriangulationClass= core::ObjectFactory::RegisterObject()
.add<OpenCV2D3DTriangulation>();
}
