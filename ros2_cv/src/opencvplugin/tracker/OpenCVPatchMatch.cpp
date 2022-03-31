#include <opencvplugin/tracker/OpenCVPatchMatch.h>

namespace ros2::opencvplugin::tracker {

int OpenCVPatchMatchClass = flow::RegisterObject("OpenCVPatchMatch is a wrapping of openCV's template matching method")
.add<OpenCVPatchMatch>();

}
