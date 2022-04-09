#include <opencvplugin/utils/OpenCVDefaultIntrinsicMatrix.h>
#include <sofa/core/ObjectFactory.h>

namespace sofa {

namespace opencvplugin {

namespace viewer {

SOFA_DECL_CLASS(OpenCVDefaultIntrinsicMatrix)
int OpenCVDefaultIntrinsicMatrixClass = core::RegisterObject("OpenCVDefaultIntrinsicMatrix")
.add<OpenCVDefaultIntrinsicMatrix>();

}

}

}
