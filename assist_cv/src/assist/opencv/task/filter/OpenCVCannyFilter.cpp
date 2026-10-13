#include <assist/opencv/task/filter/OpenCVCannyFilter.h>

namespace assist::opencv::filter {

int OpenCVCannyFilterClass = core::ObjectFactory::RegisterObject()
.add<OpenCVCannyFilter>();

}
