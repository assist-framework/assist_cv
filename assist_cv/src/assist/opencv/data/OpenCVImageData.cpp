#include <assist/opencv/data/OpenCVImageData.h>
#include <assist/core/ObjectFactory.h>
#include <assist/image/data/ImageFactory.h>

namespace assist::opencv {

int OpenCVImageDataClass = core::ObjectFactory::RegisterData()
.add<OpenCVImageData>();

}

