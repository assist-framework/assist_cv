#include <opencvplugin/export/OpenCVPNGExporter.h>

namespace sofa {

namespace opencvplugin {

namespace exporter {

SOFA_DECL_CLASS(OpenCVPNGExporter)

int OpenCVPNGExporterClass = core::RegisterObject("OpenCVPNGExporter : export PNG on key T pressed")
.add<OpenCVPNGExporter>();

}

}

}
