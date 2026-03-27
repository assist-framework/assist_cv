#include <assist/opencv/task/tracker/OpenCVOpticalFlowTracker.h>
#include <assist/core/model/nodes/DataNode.h>

namespace assist::opencv {

int OpenCVOpticalFlowTrackerClass = core::ObjectFactory::RegisterObject()
.add<OpenCVOpticalFlowTracker >(R"(* The `OpenCVOpticalFlowTracker` component performs pyramidal Lucas–Kanade optical flow tracking
     * between an initial image and a current image. It accepts a list of input 2D points to track,
     * configurable window size, iteration count and pyramid levels, and outputs the tracked point
     * positions as well as a visual output image with tracked features highlighted. The component
     * validates inputs, keeps internal grayscale buffers for processing, and produces robust per-frame
     * tracking results suitable for real-time video or sequence processing.)");

}
