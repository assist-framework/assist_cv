#include <assist/opencv/task/filter/OpenCVSharpeningFilter.h>

namespace assist::opencv::filter {

int OpenCVSharpeningFilterClass = core::ObjectFactory::RegisterObject()
.add<OpenCVSharpeningFilter>();

}
