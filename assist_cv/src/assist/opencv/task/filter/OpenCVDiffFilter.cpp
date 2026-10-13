#include <assist/opencv/task/filter/OpenCVDiffFilter.h>

namespace assist::opencv::filter {

int OpenCVDiffFilterClass = core::ObjectFactory::RegisterObject()
.add<OpenCVDiffFilter>();

}
