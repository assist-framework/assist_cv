#include <assist/opencv/task/recorder/OpenCVFileExport.h>
#include <assist/core/ObjectFactory.h>

#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>

#include <cmath>
#include <filesystem>
#include <iostream>
#include <stdexcept>

namespace assist::opencv::recorder {
namespace {

cv::Mat toBgr8(const cv::Mat& input) {
    if (input.empty())
        return {};
    cv::Mat eight;
    if (input.depth() == CV_8U)
        eight = input;
    else
        input.convertTo(eight, CV_8U);

    if (eight.channels() == 3)
        return eight;
    cv::Mat converted;
    if (eight.channels() == 1)
        cv::cvtColor(eight, converted, cv::COLOR_GRAY2BGR);
    else if (eight.channels() == 4)
        cv::cvtColor(eight, converted, cv::COLOR_BGRA2BGR);
    else
        throw std::runtime_error("OpenCV file exporter expects a 1, 3 or 4 channel image");
    return converted;
}

void ensureParent(const std::string& filename) {
    const auto parent = std::filesystem::path(filename).parent_path();
    if (!parent.empty())
        std::filesystem::create_directories(parent);
}

} // namespace

OpenCVVideoFileExport::OpenCVVideoFileExport()
    : core::TaskInput_OnAnySignal("scheduler", "Write the current image frame to a video")
    , d_in(_init("in", "OpenCV image frame to export"))
    , p_filename(_init(std::string(), "filename", "Destination video file path (MP4 codec)"))
    , p_save(_init(true, "save", "When enabled, write each incoming frame; disabling closes the video file"))
    , p_fps(_init(25.0, "fps", "Video playback rate in frames per second (must be positive)"))
{
    addRequirementsConnected({&d_in});
}

OpenCVVideoFileExport::~OpenCVVideoFileExport() {
    m_writer.release();
}

void OpenCVVideoFileExport::on_any_signal() {
    if (!p_save.getValue()) {
        m_writer.release();
        m_openFilename.clear();
        return;
    }
    const auto filename = p_filename.getValue();
    if (filename.empty()) {
        std::cerr << "[OpenCVVideoFileExport] filename is empty\n";
        return;
    }
    const double fps = p_fps.getValue();
    if (!std::isfinite(fps) || fps <= 0.0) {
        std::cerr << "[OpenCVVideoFileExport] fps must be positive and finite\n";
        return;
    }
    const cv::Mat frame = toBgr8(d_in.getValue().asCVMat());
    if (frame.empty())
        return;

    if (!m_writer.isOpened() || m_openFilename != filename || m_openSize != frame.size()) {
        m_writer.release();
        m_openFilename.clear();
        ensureParent(filename);
        if (!m_writer.open(filename, cv::VideoWriter::fourcc('m','p','4','v'), fps,
                           frame.size(), true)) {
            std::cerr << "[OpenCVVideoFileExport] unable to open " << filename << "\n";
            return;
        }
        m_openFilename = filename;
        m_openSize = frame.size();
    }
    m_writer.write(frame);
}

OpenCVPNGFileExport::OpenCVPNGFileExport()
    : core::TaskInput_OnAnySignal("scheduler", "Write current image to a numbered PNG")
    , d_in(_init("in", "Image to write"))
    , p_filename(_init(std::string(), "filename", "PNG filename prefix; a frame index and .png are appended"))
    , p_save(_init(false, "save", "When enabled, write numbered PNGs on each scheduler tick"))
{
    addRequirementsConnected({&d_in});
}

void OpenCVPNGFileExport::on_any_signal() {
    if (!p_save.getValue())
        return;
    const auto prefix = p_filename.getValue();
    if (prefix.empty()) {
        std::cerr << "[OpenCVPNGFileExport] filename is empty\n";
        return;
    }
    const cv::Mat& image = d_in.getValue().asCVMat();
    if (image.empty())
        return;
    const std::string filename = prefix + std::to_string(m_index) + ".png";
    ensureParent(filename);
    if (cv::imwrite(filename, image))
        ++m_index;
    else
        std::cerr << "[OpenCVPNGFileExport] unable to write " << filename << "\n";
}

int OpenCVVideoFileExportClass = core::ObjectFactory::RegisterObject()
    .add<OpenCVVideoFileExport>();

int OpenCVPNGFileExportClass = core::ObjectFactory::RegisterObject()
    .add<OpenCVPNGFileExport>();

} // namespace assist::opencv::recorder
