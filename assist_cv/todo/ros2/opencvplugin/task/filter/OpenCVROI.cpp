#include <opencv/filter/OpenCVROI.h>

namespace assist::opencv::filter {

int OpenCVROIClass = core::RegisterObject("OpenCVROI : compute mask from image")
.add<OpenCVROI>();

}
