#include <assist/opencv/task/utils/OpenCVProjectionComposite.h>
#include <assist/core/ObjectFactory.h>

namespace assist::opencv {

int OpenCVProjectionCompositeClass = core::RegisterObject("OpenCVProjectionComposite")
.add_task<OpenCVProjectionComposite>();

}
