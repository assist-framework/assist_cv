#include <opencv/filter/OpenCVFlipper.h>

namespace assist::opencv::filter {

int OpenCVFlipperClass = core::RegisterObject("OpenCVFlipper : wraps openCV's flip function")
.add<OpenCVFlipper>();

}
