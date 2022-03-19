#include <opencvplugin/viewer/OpenCVViewer.h>
#include <sofa/core/ObjectFactory.h>

namespace sofa {

namespace opencvplugin {

namespace viewer {

SOFA_DECL_CLASS(OpenCVViewer)

int OpenCVViewerClass = core::RegisterObject("OpenCVViewer")
.add<OpenCVViewer>();

}

}

}
