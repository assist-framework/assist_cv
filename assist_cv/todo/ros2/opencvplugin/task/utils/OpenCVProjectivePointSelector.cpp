#include <opencv/utils/OpenCVProjectivePointSelector.inl>
#include <assist/core/ObjectFactory.h>

namespace assist::opencv::utils {

int OpenCVProjectivePointSelectorClass = core::RegisterObject("OpenCVProjectivePointSelector")
.add<OpenCVProjectivePointSelector>();

}
