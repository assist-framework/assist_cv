#include "OpenCVFindFundamentalMatrix.h"
#include <ros2/flow/ObjectFactory.h>

namespace ros2::opencvplugin::utils {

int OpenCVFindFundamentalMatrixClass = flow::RegisterObject("OpenCVFindFundamentalMatrix")
.add<OpenCVFindFundamentalMatrix>();

}
