#include <opencvplugin/viewer/OpenCV2DViewer.h>
#include <sofa/core/ObjectFactory.h>

namespace sofa {

namespace opencvplugin {

namespace viewer {

SOFA_DECL_CLASS(OpenCV2DViewer)
int OpenCV2DViewerClass = core::RegisterObject("OpenCV2DViewer")
.add<OpenCV2DViewer>();

}

}

}
