#include <assist/opencv/task/filter/OpenCVSharpeningFilter.h>

namespace assist::opencv::filter {

int OpenCVSharpeningFilterClass = core::ObjectFactory::RegisterObject()
.add<OpenCVSharpeningFilter>(R"(* The `OpenCVSharpeningFilter` component sharpens an image using a Laplacian-based
     kernel. It converts the input image to grayscale, applies a convolution with a
     user-selectable Laplacian kernel, and enhances edges by subtracting the Laplacian
     from the original image. The resulting image has accentuated details and improved
     contrast along edges.)"
);

}
