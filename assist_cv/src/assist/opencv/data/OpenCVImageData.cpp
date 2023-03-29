#pragma once

#include <assist/opencv/data/OpenCVImageData.h>
#include <assist/core/ObjectFactory.h>
#include <assist/image/data/ImageFactory.h>

namespace assist::opencv {

int OpenCVImageDataClass = core::RegisterObject("OpenCVImageData")
                                   .add<core::DataNode<OpenCVImageData> >();

int OpenCVImageDataFactory = image::FactoryImage::RegisterClass()
		.add<OpenCVImageData>("OpenCVImageData");


}

