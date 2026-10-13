#include <assist/opencv/task/filter/OpenCVDilateMask.h>

namespace assist::opencv::filter {

int OpenCVDilateMaskClass = core::ObjectFactory::RegisterObject()
.add<OpenCVDilateMask>();

}
