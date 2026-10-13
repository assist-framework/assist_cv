#include <assist/core/ObjectFactory.h>
#include <assist/opencv/task/recorder/OpenCVPNGExporter.h>
#include <assist/image/data/ImageFactory.h>

namespace assist::opencv::recorder  {

int OpenCVPNGExporterClass= core::ObjectFactory::RegisterObject()
.add<OpenCVPNGExporter>();

}
