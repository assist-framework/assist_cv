#include <assist/opencv/data/OpenCVImageData.h>
#include <assist/core/ObjectFactory.h>
#include <assist/image/data/ImageFactory.h>

namespace assist::opencv {

int OpenCVImageDataClass = core::ObjectFactory::RegisterData()
.add<OpenCVImageData>(R"(* The `OpenCVImageData` class wraps an `cv::Mat` to provide a `BaseImageData`-compatible
   * image container. It supports construction and copying from raw data buffers, `BufferImageData`,
   * other `BaseImageData` instances, or another `OpenCVImageData`. The class handles multi-channel
   * images, standard pixel depths (8-bit, 16-bit, 32-bit float), and volumetric data by copying
   * only the first slice when `volumeDepth > 1`. Standard image properties such as width, height,
   * channels, depth, and volumeDepth are exposed, and the raw pixel data can be accessed as a
   * contiguous unsigned char array. Users can also access the underlying OpenCV `cv::Mat` directly
   * through `asCVMat()`. This class integrates OpenCV images into frameworks expecting `BaseImageData` objects.)");

int OpenCVImageDataFactory = image::FactoryImage::RegisterClass()
.add<OpenCVImageData>("OpenCVImageData");


}

