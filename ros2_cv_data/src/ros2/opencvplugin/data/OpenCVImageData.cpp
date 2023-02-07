#pragma once

#include <ros2/opencvplugin/data/OpenCVImageData.h>
#include <ros2/flow/ObjectFactory.h>
#include <ros2/image/ImageFactory.h>

namespace ros2::opencvplugin {

int OpenCVImageDataClass = flow::RegisterObject("OpenCVImageData")
                                   .add<flow::DataNode<OpenCVImageData> >();

int OpenCVImageDataFactory = image::FactoryImage::RegisterClass()
		.add<OpenCVImageData>("OpenCVImageData");


}

