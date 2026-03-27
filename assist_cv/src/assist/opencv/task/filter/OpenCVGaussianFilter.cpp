#include <assist/opencv/task/filter/OpenCVGaussianFilter.h>

namespace assist::opencv::filter {

int OpenCVGaussianFilterClass = core::ObjectFactory::RegisterObject()
.add<OpenCVGaussianFilter>(R"(* The `OpenCVGaussianFilter` class is an OpenCV-based image filter that applies a Gaussian blur
   * to smooth or reduce noise in an image. The filter's kernel size is controlled by the parameter
   * `p_gaussianSize`, which specifies the width and height of the Gaussian window. If the provided
   * dimensions are even, they are automatically incremented to the nearest odd number to satisfy
   * OpenCV requirements. The `apply` method performs the Gaussian blur on the input image and
   * outputs the smoothed result. This filter integrates seamlessly with Assist's OpenCV filter
   * framework and supports dynamic parameter adjustments.)"
);

}
