#include <assist/opencv/task/filter/OpenCVBoxFilter.h>

namespace assist::opencv::filter {

int OpenCVBoxFilterClass = core::RegisterObject()
.add_task<OpenCVBoxFilter>(R"(* The `OpenCVBoxFilter` component filters an input image by only keeping pixels that lie within
     * specified rectangular boxes. Pixels outside the defined boxes are set to zero. The boxes are
     * defined as a vector of `Vec4i` representing their coordinates, enabling selective masking of
     * regions of interest in images for downstream processing.)"
);

}
