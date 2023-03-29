#pragma once

#include <assist/opencv/data/ProjectionTypes.h>
#include <assist/core/ObjectFactory.h>
#include <assist/core/model/DataNode.h>

namespace assist::opencv {


int OpenProjectionDataClass = core::RegisterObject("ProjectionData")
                                   .add<core::DataNode<IntrinsicMatrixData> >()
                                   .add<core::DataNode<CornersData> >()
                                   .add<core::DataNode<ProjectionMatrixData> >();


}

