#ifdef NOINPUT

#include <assist/core/ObjectFactory.h>
#include <assist/opencv/task/utils/OpenCVDefaultIntrinsicMatrix.h>
#include <assist/image/data/ImageFactory.h>

namespace assist::opencv::utils  {

int OpenCVDefaultIntrinsicMatrixClass= core::RegisterObject("OpenCVDefaultIntrinsicMatrix")
.add_task<OpenCVDefaultIntrinsicMatrix>();

}

#endif
