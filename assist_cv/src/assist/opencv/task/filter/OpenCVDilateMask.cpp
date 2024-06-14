#include <assist/opencv/task/filter/OpenCVDilateMask.h>

namespace assist::opencv::filter {

int OpenCVDilateMaskClass = core::RegisterObject("OpenCVDilateMask : wraps openCV's dilation function")
.add_task<OpenCVDilateMask>();

}
