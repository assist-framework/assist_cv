#include <opencvplugin/viewer/OpenCVViewer.h>
#include <ros2/flow/ObjectFactory.h>
#include <ros2/flow/gl/VisualFactory.h>

namespace ros2::opencvplugin::viewer {

int OpenCVViewerClass = flow::RegisterObject("OpenCVViewer")
.add<OpenCVViewer>();

}
