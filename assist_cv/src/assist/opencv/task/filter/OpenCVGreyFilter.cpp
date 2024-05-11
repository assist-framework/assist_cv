#include <assist/opencv/task/filter/OpenCVGreyFilter.h>

namespace assist::opencv::LiverMarkerTracker {

int OpenCVGreyFilterClass = core::RegisterObject("OpenCVGreyFilter : will transform any image into a grey one and inversing intensity of each  pixel")
.add_task<OpenCVGreyFilter>();

}
