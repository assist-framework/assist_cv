#include <opencv/tracker/OpenCVORBMatcher.h>

namespace assist::opencv::tracker {

int OpenCVORBMatcherClass = core::RegisterObject("OpenCVORBMatcher : feature selection (if undefined) is done in a cv_window")
.add<OpenCVORBMatcher>();

int OpenCVORBMatcher2Class = core::RegisterObject("OpenCVORBMatcher2")
.add<OpenCVORBMatcher2>();

}
