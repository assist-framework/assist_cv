#include <assist/core/ObjectFactory.h>
#include <assist/opencv/task/streamer/OpenCVPngStreamer.h>

namespace assist::opencv::streamer {

int OpenCVPngStreamerClass= core::ObjectFactory::RegisterObject()
.add<OpenCVPngStreamer>(R"(* The `OpenCVPngStreamer` component streams PNG images from a specified directory,
     * optionally filtered by a filename prefix and sequence range. It supports large
     * collections using filenames or smaller collections using in-memory images, converting
     * them to RGB format before streaming. The node updates the image output dynamically
     * based on the scheduler signal.)"
);
}

