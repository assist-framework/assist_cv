#include <assist/opencv/task/loader/OpenCVImageFileSource.h>
#include <assist/core/ObjectFactory.h>

#include <opencv2/imgcodecs.hpp>
#include <stdexcept>

namespace assist::opencv::loader {

OpenCVImageFileSource::OpenCVImageFileSource()
    : core::TaskInput_OnModification(&p_filename)
    , p_filename(_init(core::Filename{}, "filename", "Scene-relative input image"))
    , d_image(_init("image", "Decoded OpenCV image frame"))
{}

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
    .add<OpenCVImageFileSource>(OpenCVImageFileSource::getDescription());

} // namespace assist::opencv::loader
