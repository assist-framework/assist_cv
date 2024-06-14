#include <assist/opencv/task/filter/OpenCVBoxFilter.h>

namespace assist::opencv::filter {

int OpenCVBoxFilterClass = core::RegisterObject("OpenCVBoxFilter")
.add_task<OpenCVBoxFilter>();

}
