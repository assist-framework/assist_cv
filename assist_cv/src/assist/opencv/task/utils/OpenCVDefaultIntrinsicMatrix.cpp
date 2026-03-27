#include <assist/core/ObjectFactory.h>
#include <assist/opencv/task/utils/OpenCVDefaultIntrinsicMatrix.h>
#include <assist/image/data/ImageFactory.h>

namespace assist::opencv::utils  {

int OpenCVDefaultIntrinsicMatrixClass= core::ObjectFactory::RegisterObject()
.add<OpenCVDefaultIntrinsicMatrix>(R"(
The `OpenCVDefaultIntrinsicMatrix` node computes a basic camera intrinsic matrix
either from an image resolution or directly from an input OpenCV image.
It updates the output intrinsic matrix whenever the resolution or image changes,
using centered principal points and focal lengths proportional to the image size.
)");

}
