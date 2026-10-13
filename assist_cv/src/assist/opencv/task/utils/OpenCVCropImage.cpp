#include <assist/core/ObjectFactory.h>
#include <assist/opencv/task/utils/OpenCVCropImage.h>
#include <assist/image/data/ImageFactory.h>

namespace assist::opencv::utils  {

int OpenCVCropImageClass= core::ObjectFactory::RegisterObject()
.add<OpenCVCropImage>();
}
