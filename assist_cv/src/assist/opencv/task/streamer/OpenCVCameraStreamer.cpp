#include "OpenCVCameraStreamer.h"
#include <assist/core/ObjectFactory.h>

namespace assist::opencv::streamer {

int OpenCVCameraStreamerClass = core::ObjectFactory::RegisterObject()
.add<OpenCVCameraStreamer>(R"(* The `OpenCVCameraStreamer` component streams images from a connected camera using OpenCV.
     It allows configuration of camera ID, resolution (width and height), autofocus, and color space conversion.
     Internally, it runs a separate thread to continuously grab frames from the camera.
     The `decodeImage` method retrieves the latest frame, optionally converting its color space,
     providing downstream components with real-time video input for further processing.)"
);

}

