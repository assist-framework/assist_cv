#include <assist/core/ObjectFactory.h>
#include <assist/opencv/task/tracker/OpenCVStdVectortoCvImage.h>
#include <assist/image/data/ImageFactory.h>

namespace assist::opencv::LiverMarkerTracker  {

int OpenCVOpenCVStdVectortoCvImage= core::RegisterObject("OpenCVStdVectortoCvImage")
.add_task<OpenCVStdVectortoCvImage>();

}
