#include <opencv/export/OpenCVPNGExporter.h>

namespace assist::opencv::exporter {

int OpenCVPNGExporterClass = core::RegisterObject("OpenCVPNGExporter : export PNG on key T pressed")
.add<OpenCVPNGExporter>();

}
