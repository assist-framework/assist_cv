#include <assist/opencv/task/filter/OpenCVApplyMaskFilter.h>

namespace assist::opencv::filter {

int OpenCVApplyMaskFilterClass = core::ObjectFactory::RegisterObject()
.add<OpenCVApplyMaskFilter>(R"(* The `OpenCVApplyMaskFilter` component applies a single-channel mask to an input image.
     For each pixel, the image intensity is multiplied by the corresponding mask value
     (normalized between 0 and 1), effectively keeping only the masked regions and
     setting other areas to zero. This is commonly used to isolate regions of interest
     in an image for further processing.)"
);

}
