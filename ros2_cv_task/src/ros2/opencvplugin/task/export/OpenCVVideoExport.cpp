#include <opencvplugin/export/OpenCVVideoExport.h>

namespace ros2::opencvplugin::exporter {

int OpenCVVideoExportClass = flow::RegisterObject("OpenCVVideoExport")
.add<OpenCVVideoExport>();

}
