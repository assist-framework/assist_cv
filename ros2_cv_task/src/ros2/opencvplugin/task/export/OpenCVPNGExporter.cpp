#include <opencvplugin/export/OpenCVPNGExporter.h>

namespace ros2::opencvplugin::exporter {

int OpenCVPNGExporterClass = flow::RegisterObject("OpenCVPNGExporter : export PNG on key T pressed")
.add<OpenCVPNGExporter>();

}
