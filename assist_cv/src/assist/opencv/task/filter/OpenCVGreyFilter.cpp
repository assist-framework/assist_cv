#include <assist/opencv/task/filter/OpenCVGreyFilter.h>

namespace assist::opencv::filter {

int OpenCVGreyFilterClass = core::RegisterObject()
.add_task<OpenCVGreyFilter>(R"(* The `OpenCVGreyFilter` component converts input images to grayscale, optionally
     * normalizing the pixel values and inverting black/white. For single-channel images,
     * it can convert them to 3-channel color. The task automatically reacts to parameter
     * modifications and applies the filter when triggered.)"
);

}
