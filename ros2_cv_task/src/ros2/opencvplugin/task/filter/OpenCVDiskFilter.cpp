#include <opencvplugin/filter/OpenCVDiskFilter.h>

namespace ros2::opencvplugin::filter {

int OpenCVDiskFilterClass = flow::RegisterObject("OpenCVDiskFilter")
.add<OpenCVDiskFilter>();

}
