#include <opencv/filter/OpenCVScalingFilter.h>

namespace assist::opencv::filter {

int OpenCVScalingFilterClass = core::RegisterObject("OpenCVScalingFilter scale up/down an image")
.add<OpenCVScalingFilter>();

}
