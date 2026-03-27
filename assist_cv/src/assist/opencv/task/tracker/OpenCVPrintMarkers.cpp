#include <assist/core/ObjectFactory.h>
#include <assist/opencv/task/tracker/OpenCVPrintMarkers.h>
#include <assist/image/data/ImageFactory.h>

namespace assist::opencv::LiverMarkerTracker  {

int OpenCVPrintMarkersClass= core::ObjectFactory::RegisterObject()
.add<OpenCVPrintMarkers>(R"(* The `OpenCVPrintMarkers` component draws two sets of markers—real and tracked—onto
     * an input image, annotating them with distinct colors and index numbers. The resulting
     * image is output for visualization, updating automatically when the input image or
     * marker sets change.)"
);

}
