#include <assist/opencv/task/filter/OpenCVColorFilter.h>

namespace assist::opencv::filter {

int OpenCVColorFilterClass = core::ObjectFactory::RegisterObject()
.add<OpenCVColorFilter>();

}
