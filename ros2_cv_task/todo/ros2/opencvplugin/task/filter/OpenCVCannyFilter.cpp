#include <opencvplugin/filter/OpenCVCannyFilter.h>

namespace ros2::opencvplugin::filter {

int OpenCVCannyFilterClass = flow::RegisterObject("OpenCVCannyFilter : wraps openCV's Canny edge detector")
.add<OpenCVCannyFilter>();

}
