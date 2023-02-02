#pragma once

#include <ros2/opencvplugin/data/ProjectionTypes.h>
#include <ros2/flow/ObjectFactory.h>
#include <ros2/flow/model/DataNode.h>

namespace ros2::opencvplugin {


int OpenProjectionDataClass = flow::RegisterObject("ProjectionData")
                                   .add<flow::DataNode<IntrinsicMatrixData> >()
                                   .add<flow::DataNode<CornersData> >()
                                   .add<flow::DataNode<ProjectionMatrixData> >();


}

