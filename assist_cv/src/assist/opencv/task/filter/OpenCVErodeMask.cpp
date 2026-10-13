#include <assist/opencv/task/filter/OpenCVErodeMask.h>

namespace assist::opencv::filter {

int OpenCVErodeMaskClass = core::ObjectFactory::RegisterObject()
.add<OpenCVErodeMask>();

}
