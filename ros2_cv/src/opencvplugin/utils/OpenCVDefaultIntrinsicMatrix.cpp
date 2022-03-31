#include <opencvplugin/utils/OpenCVDefaultIntrinsicMatrix.h>
#include <ros2/flow/ObjectFactory.h>

namespace ros2::opencvplugin::viewer {

int OpenCVDefaultIntrinsicMatrixClass = flow::RegisterObject("OpenCVDefaultIntrinsicMatrix")
.add<OpenCVDefaultIntrinsicMatrix>();

}

