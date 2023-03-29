#include <opencv/filter/OpenCVUndistortFilter.h>

namespace assist::opencv::filter {

int OpenCVUndistortFilterClass = core::RegisterObject("OpenCVUndistortFilter")
.add<OpenCVUndistortFilter>();

}
