#include <ros2/opencvplugin/task/utils/OpenCV3D2DConverter.h>

namespace ros2::opencvplugin {

	int OpenCV3D2DConverterClass = flow::RegisterObject("OpenCV3D2DConverter")
			.add<OpenCV3D2DConverter>();

}
