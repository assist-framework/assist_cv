#include <assist/core/ObjectFactory.h>
#include <assist/opencv/task/tracker/OpenCVStdVectortoCvImage.h>
#include <assist/image/data/ImageFactory.h>

namespace assist::opencv::Tools  {

int OpenCVStdVectortoCvImageClass= core::ObjectFactory::RegisterObject()
.add<OpenCVStdVectortoCvImage>();

}
