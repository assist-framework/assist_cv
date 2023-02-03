#include <opencvplugin/filter/OpenCVDiffFilter.h>

namespace ros2::opencvplugin::filter {

int OpenCVDiffFilterClass = flow::RegisterObject("OpenCVDiffFilter : absolute difference between two images (openCV's absdiff)")
.add<OpenCVDiffFilter>();

}
