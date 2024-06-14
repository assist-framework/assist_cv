#include <assist/opencv/task/filter/OpenCVDiffFilter.h>

namespace assist::opencv::filter {

int OpenCVDiffFilterClass = core::RegisterObject("OpenCVDiffFilter : absolute difference between two images (openCV's absdiff)")
.add_task<OpenCVDiffFilter>();

}
