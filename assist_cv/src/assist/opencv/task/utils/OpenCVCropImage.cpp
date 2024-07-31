#include <assist/core/ObjectFactory.h>
#include <assist/opencv/task/utils/OpenCVCropImage.h>
#include <assist/image/data/ImageFactory.h>

namespace assist::opencv::utils  {

int OpenCVCropImageClass= core::RegisterObject("OpenCVCropImage")
.add_task<OpenCVCropImage>();
}
