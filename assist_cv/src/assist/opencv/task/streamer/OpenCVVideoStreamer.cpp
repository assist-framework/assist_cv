#include <assist/core/ObjectFactory.h>
#include <assist/opencv/task/streamer/OpenCVVideoStreamer.h>
#include <assist/image/data/ImageFactory.h>

namespace assist::opencv::streamer  {

int OpenCVVideoStreamerClass= core::ObjectFactory::RegisterObject()
.add<OpenCVVideoStreamer>(R"(* The `OpenCVVideoStreamer` component streams images from a video file using OpenCV.
     It supports both small and large videos: for small videos, it caches frames in memory for fast replay,
     while for large videos it reads frames sequentially to avoid memory overflow.
     The component automatically handles reopening the file when the end is reached and provides the latest frame
     via the `decodeImage` method. The video file path is set through the `Filename` parameter.)"
);
}
