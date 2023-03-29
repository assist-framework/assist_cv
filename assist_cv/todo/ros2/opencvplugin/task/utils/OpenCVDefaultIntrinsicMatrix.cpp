#include <opencv/utils/OpenCVDefaultIntrinsicMatrix.h>
#include <assist/core/ObjectFactory.h>

namespace assist::opencv::viewer {

int OpenCVDefaultIntrinsicMatrixClass = core::RegisterObject("OpenCVDefaultIntrinsicMatrix")
.add<OpenCVDefaultIntrinsicMatrix>();

}

