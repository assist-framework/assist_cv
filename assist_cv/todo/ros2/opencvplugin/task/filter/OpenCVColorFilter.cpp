#include <opencv/filter/OpenCVColorFilter.h>

namespace assist::opencv::filter {

int OpenCVColorFilterClass = core::RegisterObject("OpenCVColorFilter : filters colors in a predfined RGB range")
.add<OpenCVColorFilter>();

}
