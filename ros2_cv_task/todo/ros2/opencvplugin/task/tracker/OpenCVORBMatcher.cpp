#include <opencvplugin/tracker/OpenCVORBMatcher.h>

namespace ros2::opencvplugin::tracker {

int OpenCVORBMatcherClass = flow::RegisterObject("OpenCVORBMatcher : feature selection (if undefined) is done in a cv_window")
.add<OpenCVORBMatcher>();

int OpenCVORBMatcher2Class = flow::RegisterObject("OpenCVORBMatcher2")
.add<OpenCVORBMatcher2>();

}
