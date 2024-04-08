#include <assist/core/ObjectFactory.h>
#include <assist/opencv/task/Ultrasound/OpenCVCropImage.h>
#include <assist/image/data/ImageFactory.h>

namespace assist::opencv::Ultrasound  {

int OpenCVOpenCVCropImage= core::RegisterObject("OpenCVCropImage")
.add_task<OpenCVCropImage>();
}
