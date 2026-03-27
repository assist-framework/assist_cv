#include <assist/core/ObjectFactory.h>
#include <assist/opencv/task/loader/OpenCVImageLoader.h>
#include <assist/image/data/ImageFactory.h>

namespace assist::opencv::loader  {

int OpenCVImageLoaderClass= core::ObjectFactory::RegisterObject()
.add<OpenCVImageLoader>(R"(* The `OpenCVImageLoader` component provides a base class for loading images
     * from a file source. It optionally converts images from BGR to RGB and
     * streams them as OpenCV matrices for further processing in the task graph.
     * Inputs include the filename and a parameter controlling BGR-to-RGB conversion.)"
);

}
