#include <assist/opencv/task/filter/OpenCVGreyFilter.h>

namespace assist::opencv::filter {

int OpenCVGreyFilterClass = core::ObjectFactory::RegisterObject()
.add<OpenCVGreyFilter>();

}
