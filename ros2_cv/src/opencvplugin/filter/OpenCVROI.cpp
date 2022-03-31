#include <opencvplugin/filter/OpenCVROI.h>

namespace ros2::opencvplugin::filter {

int OpenCVROIClass = flow::RegisterObject("OpenCVROI : compute mask from image")
.add<OpenCVROI>();

}
