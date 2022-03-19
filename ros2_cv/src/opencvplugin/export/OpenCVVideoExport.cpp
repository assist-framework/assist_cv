#include <opencvplugin/export/OpenCVVideoExport.h>

namespace sofa {

namespace opencvplugin {

namespace exporter {

SOFA_DECL_CLASS(OpenCVVideoExport)

int OpenCVVideoExportClass = core::RegisterObject("OpenCVVideoExport")
.add<OpenCVVideoExport>();

}

}

}
