#include <assist/opencv/task/tracker/OpenCVOpticalFlowTracker.h>
#include <assist/core/model/nodes/DataNode.h>

namespace assist::opencv {

int OpenCVOpticalFlowTrackerClass = core::ObjectFactory::RegisterObject()
.add<OpenCVOpticalFlowTracker>();

}
