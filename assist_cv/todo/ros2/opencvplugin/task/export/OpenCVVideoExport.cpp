#include <opencv/export/OpenCVVideoExport.h>

namespace assist::opencv::exporter {

int OpenCVVideoExportClass = core::RegisterObject("OpenCVVideoExport")
.add<OpenCVVideoExport>();

}
