#include <opencvplugin/filter/OpenCVUndistortFilter.h>

namespace ros2::opencvplugin::filter {

int OpenCVUndistortFilterClass = flow::RegisterObject("OpenCVUndistortFilter")
.add<OpenCVUndistortFilter>();

}
