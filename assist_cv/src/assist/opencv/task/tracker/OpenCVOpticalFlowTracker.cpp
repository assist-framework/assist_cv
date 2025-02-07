#include <assist/opencv/task/tracker/OpenCVOpticalFlowTracker.h>
#include <assist/core/model/nodes/DataNode.h>

namespace assist::opencv {

int OpenCVOpticalFlowTrackerClass = core::RegisterObject("OpenCVOpticalFlowTracker")
.add_task<OpenCVOpticalFlowTracker >();

}
