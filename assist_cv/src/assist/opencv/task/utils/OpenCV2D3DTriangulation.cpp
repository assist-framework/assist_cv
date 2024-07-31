#include <assist/core/ObjectFactory.h>
#include <assist/opencv/task/utils/OpenCV2D3DTriangulation.h>
#include <assist/image/data/ImageFactory.h>

namespace assist::opencv::utils  {

int OpenCV2D3DTriangulationClass= core::RegisterObject("OpenCV2D3DTriangulation")
.add_task<OpenCV2D3DTriangulation>();
}
