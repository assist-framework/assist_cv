#include <assist/opencv/task/filter/OpenCVThresholdFilter.h>

namespace assist::opencv::filter {

int OpenCVThresholdFilterClass = core::RegisterObject("OpenCVThresholdFilter : binarizes image")
.add_task<OpenCVThresholdFilter>();

}
