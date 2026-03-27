#include <assist/opencv/task/filter/OpenCVCannyFilter.h>

namespace assist::opencv::filter {

int OpenCVCannyFilterClass = core::ObjectFactory::RegisterObject()
.add<OpenCVCannyFilter>(R"(* The `OpenCVCannyFilter` component applies the Canny edge detection algorithm to an input image.
     * It first converts the image to grayscale if necessary, and then detects edges using the
     * lower and upper thresholds specified by the `d_cannyRangeThreshold` parameter. The output
     * image highlights detected edges as white lines on a black background.)"
);

}
