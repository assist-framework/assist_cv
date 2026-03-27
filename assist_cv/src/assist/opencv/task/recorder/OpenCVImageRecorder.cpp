#include <assist/core/ObjectFactory.h>
#include <assist/opencv/task/recorder/OpenCVImageRecorder.h>
#include <assist/image/data/ImageFactory.h>

namespace assist::opencv::recorder  {

int OpenCVImageRecorderClass= core::ObjectFactory::RegisterObject()
.add<OpenCVImageRecorder>(R"(* The `OpenCVImageRecorder` node saves input images to disk when a button is pressed.
     * It takes an image, a filename, and a trigger button as inputs. When the button
     * is activated, it validates the filename and writes the image to disk using OpenCV,
     * providing a simple mechanism to capture and store images within the task graph.)"
);

}
