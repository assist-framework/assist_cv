#include <assist/opencv/task/filter/OpenCVBoxFilter.h>

namespace assist::opencv::filter {

int OpenCVBoxFilterClass = core::ObjectFactory::RegisterObject()
.add<OpenCVBoxFilter>();

}
