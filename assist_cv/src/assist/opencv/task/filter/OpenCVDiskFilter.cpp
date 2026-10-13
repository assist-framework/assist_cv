#include <assist/opencv/task/filter/OpenCVDiskFilter.h>

namespace assist::opencv::filter {

int OpenCVDiskFilterClass = core::ObjectFactory::RegisterObject()
.add<OpenCVDiskFilter>();

}
