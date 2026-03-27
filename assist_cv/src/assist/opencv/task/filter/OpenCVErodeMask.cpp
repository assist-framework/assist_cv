#include <assist/opencv/task/filter/OpenCVErodeMask.h>

namespace assist::opencv::filter {

int OpenCVErodeMaskClass = core::ObjectFactory::RegisterObject()
.add<OpenCVErodeMask>(R"(* The `OpenCVErodeMask` component applies an erosion operation to a binary input mask.
     * It uses a structuring element of configurable kernel size to erode the mask, effectively
     * shrinking white regions and removing small noise. The kernel size can be adjusted via the
     * `p_kernel_size` parameter.)"
);

}
