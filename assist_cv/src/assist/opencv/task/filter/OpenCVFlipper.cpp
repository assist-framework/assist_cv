#include <assist/opencv/task/filter/OpenCVFlipper.h>

namespace assist::opencv::filter {

int OpenCVFlipperClass = core::RegisterObject("OpenCVFlipper : wraps openCV's flip function")
.add_task<OpenCVFlipper>();

}
