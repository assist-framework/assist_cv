#include <assist/opencv/task/filter/OpenCVSharpeningFilter.h>

namespace assist::opencv::filter {

int OpenCVSharpeningFilterClass = core::RegisterObject("OpenCVSharpeningFilter")
.add_task<OpenCVSharpeningFilter>();

}
