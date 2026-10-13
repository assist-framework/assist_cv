#include <assist/opencv/task/loader/OpenCVImageFileSource.h>
#include <assist/core/ObjectFactory.h>

#include <opencv2/imgcodecs.hpp>
#include <stdexcept>

namespace assist::opencv::loader {

OpenCVImageFileSource::OpenCVImageFileSource()
    : p_filename(_init(core::Filename{}, "filename", "Input image file path, resolved relative to the scene when applicable"))
    , d_image(_init("image", "Decoded OpenCV image frame"))
{
    addInputModification({&p_filename});
}

void OpenCVImageFileSource::on_modification(core::TaskEvent_Modification*) {
    execute();
}

void OpenCVImageFileSource::on_validation(core::TaskEvent_TaskValidation*) {
    execute();
}

void OpenCVImageFileSource::execute() {
    const auto& filename = p_filename.getValue();
    if (filename.empty()) {
        d_image.beginEdit().asCVMat().release();
        d_image.endEdit();
        return;
    }
    const auto path = filename.getFullPath();
    cv::Mat decoded = cv::imread(path, cv::IMREAD_UNCHANGED);
    if (decoded.empty())
        throw std::runtime_error("OpenCVImageFileSource: cannot read '" + path + "'");
    // Keep cv::Mat's reference-counted pixel buffer owned by OpenCVImageData.
    d_image.beginEdit().asCVMat() = std::move(decoded);
    d_image.endEdit();
}

static int imageFileSourceRegistration = core::ObjectFactory::RegisterObject()
    .add<OpenCVImageFileSource>();

} // namespace assist::opencv::loader
