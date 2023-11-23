#include <assist/opencv/task/filter/OpenCVDiskFilter.h>

namespace assist::opencv {

int OpenCVDiskFilterClass = core::RegisterObject("OpenCVDiskFilter")
.add_task<OpenCVDiskFilter>();

}
