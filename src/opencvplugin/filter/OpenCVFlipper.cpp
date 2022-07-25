#include <opencvplugin/filter/OpenCVFlipper.h>

namespace ros2::opencvplugin::filter {

int OpenCVFlipperClass = flow::RegisterObject("OpenCVFlipper : wraps openCV's flip function")
.add<OpenCVFlipper>();

}
