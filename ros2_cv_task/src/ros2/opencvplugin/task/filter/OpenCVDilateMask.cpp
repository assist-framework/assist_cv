#include <ros2/opencvplugin/task/filter/OpenCVDilateMask.h>

namespace ros2::opencvplugin {

int OpenCVDilateMaskClass = flow::RegisterObject("OpenCVDilateMask : wraps openCV's dilation function")
.add<OpenCVDilateMask>();

}
