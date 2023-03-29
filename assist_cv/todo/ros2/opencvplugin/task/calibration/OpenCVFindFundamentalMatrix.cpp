#include "OpenCVFindFundamentalMatrix.h"
#include <assist/core/ObjectFactory.h>

namespace assist::opencv::utils {

int OpenCVFindFundamentalMatrixClass = core::RegisterObject("OpenCVFindFundamentalMatrix")
.add<OpenCVFindFundamentalMatrix>();

}
