#include <assist/opencv/task/filter/OpenCVSobelFilter.h>

namespace assist::opencv::filter {

int OpenCVSobelFilterClass = core::ObjectFactory::RegisterObject()
.add<OpenCVSobelFilter>();

}
