#include <assist/core/ObjectFactory.h>
#include <assist/opencv/task/recorder/OpenCVPNGExporter.h>
#include <assist/image/data/ImageFactory.h>

namespace assist::opencv::recorder  {

int OpenCVPNGExporterClass= core::ObjectFactory::RegisterObject()
.add<OpenCVPNGExporter>(R"(* The `OpenCVPNGExporter` class exports incoming OpenCV images as PNG files.
     * It optionally resizes images, converts them to RGB, and saves them using a filename prefix.
     * The task is triggered via a scheduler signal, and saving is controlled with a boolean parameter.)"
);

}
