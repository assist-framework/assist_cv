#include <opencvplugin/utils/OpenCV3D2DConverter.h>

namespace ros2::opencvplugin::tracker {

int OpenCV3D2DConverterClass = flow::RegisterObject("OpenCV3D2DConverter")
.add<OpenCV3D2DConverter>();

}
