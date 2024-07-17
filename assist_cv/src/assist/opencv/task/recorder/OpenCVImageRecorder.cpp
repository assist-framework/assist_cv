#include <assist/core/ObjectFactory.h>
#include <assist/opencv/task/recorder/OpenCVImageRecorder.h>
#include <assist/image/data/ImageFactory.h>

namespace assist::opencv::recorder  {

int OpenCVImageRecorderClass= core::RegisterObject("OpenCVImageRecorder")
.add_task<OpenCVImageRecorder>();

}
