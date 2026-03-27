#include <assist/core/ObjectFactory.h>
#include <assist/opencv/task/tracker/OpenCVStdVectortoCvImage.h>
#include <assist/image/data/ImageFactory.h>

namespace assist::opencv::Tools  {

int OpenCVStdVectortoCvImageClass= core::ObjectFactory::RegisterObject()
.add<OpenCVStdVectortoCvImage>(R"(* The OpenCVStdVectortoCvImage node converts a std::vector<double> containing
* image pixel values into an OpenCV image. It supports optional transposition,
* normalization to 0–255, and resizing to a target resolution. The node reacts to
* modifications of the input vector and parameter changes (resolution/size/transposition/normalization)
* as well as task validation events, producing an OpenCVImageData output for downstream processing.)");

}
