#include <opencv/filter/OpenCVUpdateFilter.h>

namespace assist::opencv::filter {

int OpenCVUpdateFilterClass = core::RegisterObject("OpenCVUpdateFilter")
.add<OpenCVUpdateFilter>();

}
