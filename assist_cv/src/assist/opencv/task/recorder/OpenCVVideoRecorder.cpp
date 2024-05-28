#include <assist/core/ObjectFactory.h>
#include <assist/opencv/task/recorder/OpenCVVideoRecorder.h>
#include <assist/image/data/ImageFactory.h>

namespace assist::opencv::recorder  {

int OpenCVOpenCVVideoRecorder= core::RegisterObject("OpenCVVideoRecorder")
.add_task<OpenCVVideoRecorder>();
}
