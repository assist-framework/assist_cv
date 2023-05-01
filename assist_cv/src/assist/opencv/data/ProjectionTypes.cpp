#include <assist/opencv/data/ProjectionTypes.h>
#include <assist/core/ObjectFactory.h>
#include <assist/core/model/DataNode.h>

namespace assist::opencv {


int OpenProjectionDataClass = core::RegisterObject("ProjectionData")
.add_data<IntrinsicMatrixData >()
.add_data<CornersData >()
.add_data<ProjectionMatrixData >();


}

