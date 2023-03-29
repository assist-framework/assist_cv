#include <opencv/filter/OpenCVDiskFilter.h>

namespace assist::opencv::filter {

int OpenCVDiskFilterClass = core::RegisterObject("OpenCVDiskFilter")
.add<OpenCVDiskFilter>();

}
