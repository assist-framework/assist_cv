#include <opencv/utils/OpenCVContourDraw.inl>
#include <assist/core/ObjectFactory.h>

namespace assist::opencv::utils {

int OpenCVContourDrawClass = core::RegisterObject("OpenCVContourDraw")
.add<OpenCVContourDraw>();

}

