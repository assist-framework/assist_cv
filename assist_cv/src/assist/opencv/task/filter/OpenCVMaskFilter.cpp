#include <assist/opencv/task/filter/OpenCVMaskFilter.h>

namespace assist::opencv::filter {

int OpenCVImageMaskFilterClass = core::ObjectFactory::RegisterObject()
.add<OpenCVImageMaskFilter>(R"(* The `OpenCVImageMaskFilter` component applies a color-based mask to an input image.
     * It uses a reference mask image to identify pixels of a specified color and replaces all other
     * pixels with a defined replacement color. This enables selective masking of image regions
     * based on color, effectively filtering out unwanted parts of the image for further processing.)"
);

}
