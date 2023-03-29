#include <opencv/filter/OpenCVGrabCut.h>

namespace assist::opencv::filter {

int OpenCVGrabCutClass = core::RegisterObject("OpenCVGrabCut wrapper as a sofa component")
.add<OpenCVGrabCut>();

}
