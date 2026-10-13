#include <assist/core/ObjectFactory.h>
#include <assist/opencv/task/loader/OpenCVImageLoader.h>
#include <assist/image/data/ImageFactory.h>

namespace assist::opencv::loader  {

int OpenCVImageLoaderClass= core::ObjectFactory::RegisterObject()
.add<OpenCVImageLoader>();

}
