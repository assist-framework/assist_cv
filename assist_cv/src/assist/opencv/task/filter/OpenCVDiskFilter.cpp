#include <assist/opencv/task/filter/OpenCVDiskFilter.h>

namespace assist::opencv::filter {

int OpenCVDiskFilterClass = core::RegisterObject("OpenCVDiskFilter")
.add_task<OpenCVDiskFilter>();

}
