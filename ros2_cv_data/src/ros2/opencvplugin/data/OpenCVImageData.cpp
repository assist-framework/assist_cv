#pragma once

#include <ros2/opencvplugin/data/OpenCVImageData.h>
#include <ros2/flow/ObjectFactory.h>

namespace ros2::image {

int OpenCVImageDataClass = flow::RegisterObject("OpenCVImageData")
                                   .add<flow::DataNode<OpenCVImageData> >();


}

