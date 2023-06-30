#include <assist/opencv/data/OpenCVImageData.h>
#include <assist/core/ObjectFactory.h>
#include <assist/image/data/ImageFactory.h>
#include <assist/core/components/FreezeData.h>

namespace assist::opencv {

int OpenCVImageDataClass = core::RegisterObject("OpenCVImageData")
.add_data<OpenCVImageData>();

int OpenCVImageDataFactory = image::FactoryImage::RegisterClass()
.add<OpenCVImageData>("OpenCVImageData");

int FreezeDataOpenCVImageDataFactory = core::RegisterObject("FreezeData<OpenCVImageData>")
.add_task<core::FreezeData<OpenCVImageData>>();


}

