#include <assist/opencv/task/filter/OpenCVCannyFilter.h>

namespace assist::opencv::filter {

int OpenCVCannyFilterClass = core::RegisterObject("OpenCVCannyFilter : wraps openCV's Canny edge detector")
.add_task<OpenCVCannyFilter>();

}
