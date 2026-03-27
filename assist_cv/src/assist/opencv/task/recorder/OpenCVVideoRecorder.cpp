#include <assist/core/ObjectFactory.h>
#include <assist/opencv/task/recorder/OpenCVVideoRecorder.h>
#include <assist/image/data/ImageFactory.h>

namespace assist::opencv::recorder  {

int OpenCVVideoRecorderClass= core::ObjectFactory::RegisterObject()
.add<OpenCVVideoRecorder>(R"(* The `OpenCVVideoRecorder` component streams images from an input source, records them to disk as individual frames,
     * and compiles them into a video file upon user request. It supports starting, saving, or discarding the recording
     * using button inputs, handles optional resolution resizing, and computes the video frame rate for output.
     * The scheduler signal drives the recording process within the task graph.)");

}
