#include <opencvplugin/utils/OpenCV2D3DTriangulation.h>

namespace ros2::opencvplugin::tracker {

int OpenCV2D3DTriangulationClass = flow::RegisterObject("OpenCV2D3DTriangulation")
.add<OpenCV2D3DTriangulation>();

}
