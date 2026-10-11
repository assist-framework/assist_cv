#include <assist/opencv/task/utils/OpenCVImageBufferConvert.h>
#include <assist/core/ObjectFactory.h>

#include <opencv2/core.hpp>
#include <cstring>
#include <stdexcept>

namespace assist::opencv::utils {
namespace {

image::PixelType pixelTypeFromCV(int depth) {
    switch (depth) {
    case CV_8U: return image::PixelType::UInt8;
    case CV_16U: return image::PixelType::UInt16;
    case CV_16S: return image::PixelType::Int16;
    case CV_32S: return image::PixelType::Int32;
    case CV_32F: return image::PixelType::Float32;
    case CV_64F: return image::PixelType::Float64;
    default:
        throw std::runtime_error("OpenCVToImageBuffer: unsupported signed 8-bit CV data");
    }
}

int depthFromPixelType(image::PixelType type) {
    switch (type) {
    case image::PixelType::UInt8: return CV_8U;
    case image::PixelType::UInt16: return CV_16U;
    case image::PixelType::Int16: return CV_16S;
    case image::PixelType::Int32: return CV_32S;
    case image::PixelType::Float32: return CV_32F;
    case image::PixelType::Float64: return CV_64F;
    default:
        throw std::runtime_error("ImageBufferToOpenCV: unsupported image scalar type");
    }
}

} // namespace

OpenCVToImageBuffer::OpenCVToImageBuffer()
    : d_image(_init("image", "Input OpenCV frame"))
    , d_buffer(_init("buffer", "Native ASSIST image buffer"))
{
    addRequirementsConnected({&d_image});
    addInputModification({&d_image});
}

void OpenCVToImageBuffer::on_modification(core::TaskEvent_Modification*) { convert(); }
void OpenCVToImageBuffer::on_validation(core::TaskEvent_TaskValidation*) { convert(); }

void OpenCVToImageBuffer::convert()
{
    const cv::Mat& src = d_image.getValue().asCVMat();
    image::BufferImageData output;
    if (!src.empty()) {
        const auto type = pixelTypeFromCV(src.depth());
        output.resizeTyped(static_cast<unsigned>(src.cols),
                           static_cast<unsigned>(src.rows),
                           static_cast<unsigned>(src.channels()),
                           type, static_cast<unsigned>(src.elemSize1()));
        const std::size_t rowBytes = static_cast<std::size_t>(src.cols) * src.elemSize();
        for (int y = 0; y < src.rows; ++y)
            std::memcpy(output.data() + static_cast<std::size_t>(y) * rowBytes,
                        src.ptr(y), rowBytes);
    }
    d_buffer.setValue(output);
}

ImageBufferToOpenCV::ImageBufferToOpenCV()
    : d_buffer(_init("buffer", "Native ASSIST image buffer input"))
    , d_image(_init("image", "OpenCV frame output"))
{
    addRequirementsConnected({&d_buffer});
    addInputModification({&d_buffer});
}

void ImageBufferToOpenCV::on_modification(core::TaskEvent_Modification*) { convert(); }
void ImageBufferToOpenCV::on_validation(core::TaskEvent_TaskValidation*) { convert(); }

void ImageBufferToOpenCV::convert()
{
    const image::BufferImageData& input = d_buffer.getValue();
    OpenCVImageData result;
    if (!input.empty()) {
        if (input.volumeDepth() != 1)
            throw std::runtime_error("ImageBufferToOpenCV requires exactly one image slice");
        const int depth = depthFromPixelType(input.pixelType());
        const int channels = static_cast<int>(input.channels());
        if (channels < 1 || channels > CV_CN_MAX)
            throw std::runtime_error("ImageBufferToOpenCV: invalid channel count");
        cv::Mat frame(static_cast<int>(input.height()),
                      static_cast<int>(input.width()),
                      CV_MAKETYPE(depth, channels));
        const std::size_t rowBytes = input.packedRowBytes();
        for (unsigned y = 0; y < input.height(); ++y) {
            std::memcpy(frame.ptr(static_cast<int>(y)),
                        input.data() + static_cast<std::size_t>(y) * input.rowStrideBytes(),
                        rowBytes);
        }
        result.asCVMat() = std::move(frame);
    }
    d_image.setValue(result);
}

int OpenCVToImageBufferClass = core::ObjectFactory::RegisterObject()
    .add<OpenCVToImageBuffer>(
        "Convert an OpenCV image into native ASSIST BufferImageData, copying"
        " image rows and preserving signedness and channel depth.");

int ImageBufferToOpenCVClass = core::ObjectFactory::RegisterObject()
    .add<ImageBufferToOpenCV>(
        "Convert a native ASSIST single-frame BufferImageData to OpenCV image"
        " without changing channel ordering or signedness.");

} // namespace assist::opencv::utils
