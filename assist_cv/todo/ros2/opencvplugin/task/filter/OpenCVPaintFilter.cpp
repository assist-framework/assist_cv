#include <opencv/filter/OpenCVPaintFilter.h>

namespace assist::opencv::filter {

int OpenCVPaintFilterClass = core::RegisterObject("OpenCVPaintFilter")
.add<OpenCVPaintFilter>();

}
