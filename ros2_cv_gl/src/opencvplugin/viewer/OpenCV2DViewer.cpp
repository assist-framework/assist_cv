#include <opencvplugin/viewer/OpenCV2DViewer.h>
#include <ros2/flow/ObjectFactory.h>

namespace ros2::opencvplugin::viewer {
#ifdef NOT_COMPILING
int OpenCV2DViewerClass = flow::RegisterObject("OpenCV2DViewer")
.add<OpenCV2DViewer>();
#endif

}
