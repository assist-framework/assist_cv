#include <assist/core/ObjectFactory.h>
#include <assist/opencv/task/utils/OpenCV2D3DTriangulation.h>
#include <assist/image/data/ImageFactory.h>

namespace assist::opencv::utils  {

int OpenCV2D3DTriangulationClass= core::ObjectFactory::RegisterObject()
.add<OpenCV2D3DTriangulation>(R"(* The OpenCV2D3DTriangulation node triangulates corresponding 2D points from two camera views
* into 3D coordinates. It takes two sets of 2D points and their respective projection matrices,
* performs homogeneous coordinate triangulation using OpenCV, and outputs a vector of 3D points
* suitable for downstream processing in a 3D reconstruction or tracking pipeline.)");
}
