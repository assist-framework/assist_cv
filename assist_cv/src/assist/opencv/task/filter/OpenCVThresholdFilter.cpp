#include <assist/opencv/task/filter/OpenCVThresholdFilter.h>

namespace assist::opencv::filter {

int OpenCVThresholdFilterClass = core::ObjectFactory::RegisterObject()
.add<OpenCVThresholdFilter>();

}
