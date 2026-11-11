#include <assist/opencv/task/loader/OpenCVImageFileSource.h>
#include <assist/core/ObjectFactory.h>

#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>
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

OpenCVImageSourceSwitch::OpenCVImageSourceSwitch()
    : l_recorded(_init("recorded", "Recorded image source"))
    , l_live(_init("live", "Externally scheduled camera frame"))
    , p_use_live(_init(false, "use_live", "Select live input rather than recorded input"))
    , p_live_rgb(_init(true, "live_rgb", "Convert RGB(A) camera frames to BGR(A) for OpenCV segmentation"))
    , d_image(_init("image", "Selected image in OpenCV BGR(A) channel order"))
{
    addInputModification({&l_recorded, &l_live, &p_use_live, &p_live_rgb});
}

OpenCVImageSourceSwitch::~OpenCVImageSourceSwitch() {
    get_modification_policy().delInput(&l_recorded);
    get_modification_policy().delInput(&l_live);
    get_modification_policy().delInput(&p_use_live);
    get_modification_policy().delInput(&p_live_rgb);
}

void OpenCVImageSourceSwitch::on_modification(core::TaskEvent_Modification*) {
    execute();
}

void OpenCVImageSourceSwitch::on_validation(core::TaskEvent_TaskValidation*) {
    execute();
}

void OpenCVImageSourceSwitch::execute() {
    const bool useLive = p_use_live.getValue();
    const auto & input = useLive ? l_live : l_recorded;
    auto & result = d_image.beginEdit().asCVMat();
    if (!input.isConnected()) {
        result.release();
    } else {
        const cv::Mat & frame = input.getValue().asCVMat();
        if (useLive && p_live_rgb.getValue() && !frame.empty() && frame.channels() == 3)
            cv::cvtColor(frame, result, cv::COLOR_RGB2BGR);
        else if (useLive && p_live_rgb.getValue() && !frame.empty() && frame.channels() == 4)
            cv::cvtColor(frame, result, cv::COLOR_RGBA2BGRA);
        else
            result = frame;
    }
    d_image.endEdit();
}

static int imageSourceSwitchRegistration = core::ObjectFactory::RegisterObject()
    .add<OpenCVImageSourceSwitch>();

} // namespace assist::opencv::loader
