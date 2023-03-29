#include <opencv/tracker/OpenCVPatchMatch.h>

namespace assist::opencv::tracker {

int OpenCVPatchMatchClass = core::RegisterObject("OpenCVPatchMatch is a wrapping of openCV's template matching method")
.add<OpenCVPatchMatch>();

}
