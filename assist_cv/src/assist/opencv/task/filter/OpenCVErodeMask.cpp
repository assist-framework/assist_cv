#include <assist/opencv/task/filter/OpenCVErodeMask.h>

namespace assist::opencv::filter {

int OpenCVErodeMaskClass = core::RegisterObject("OpenCVErodeMask : wraps openCV's erosion function")
.add_task<OpenCVErodeMask>();

}
