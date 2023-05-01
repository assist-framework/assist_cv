#include <assist/opencv/task/tracker/OpenCVOpticalFlowTracker.h>
#include <assist/core/model/DataNode.h>

namespace assist::opencv {

int OpenCVOpticalFlowTrackerClass = core::RegisterObject("OpenCVOpticalFlowTracker")
.add_task<OpenCVOpticalFlowTracker >();

}
