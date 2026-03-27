#include <assist/opencv/task/filter/OpenCVColorFilter.h>

namespace assist::opencv::filter {

int OpenCVColorFilterClass = core::ObjectFactory::RegisterObject()
.add<OpenCVColorFilter>(R"(* The `OpenCVColorFilter` component performs color-based filtering on input images.
     * It allows defining minimum and maximum color thresholds, and optionally modifies pixels
     * that are inside or outside this color range. The component supports 1, 3, and 4 channel images,
     * enabling selective color replacement or masking for downstream image processing tasks.)"
);

}
