#include <assist/opencv/task/filter/OpenCVSobelFilter.h>

namespace assist::opencv::filter {

int OpenCVSobelFilterClass = core::ObjectFactory::RegisterObject()
.add<OpenCVSobelFilter>(R"(* The `OpenCVSobelFilter` component applies the Sobel operator to an input image to approximate
     * its derivatives in the horizontal and vertical directions. It first converts the image to
     * grayscale, computes the gradients along X and Y axes using Sobel, converts them to absolute
     * values, and then combines them to produce an output image that highlights edges and intensity
     * changes.)"
);

}
