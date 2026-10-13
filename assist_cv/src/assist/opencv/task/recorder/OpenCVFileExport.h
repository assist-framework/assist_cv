#pragma once

#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/core/model/tasks/TaskRequirements.h>
#include <assist/opencv/data/OpenCVImageData.h>
#include <opencv2/core.hpp>
#include <opencv2/videoio.hpp>

#include <string>

namespace assist::opencv::recorder {

// Continuous, signal-driven replacement for the legacy OpenCVVideoExport.
// Unlike OpenCVVideoRecorder, this writes immediately while save is enabled.
class OpenCVVideoFileExport : public core::SimpleTaskNode,
                              public core::TaskRequirement_Connected,
                              public core::TaskInput_OnAnySignal {
public:
    static const char* getDescription() {
        return "Write incoming frames to a video file on scheduler signals while saving is enabled.";
    }

    core::DataLinkIn<OpenCVImageData> d_in;
    core::Params<std::string> p_filename;
    core::Params<bool> p_save;
    core::Params<double> p_fps;

    OpenCVVideoFileExport();
    ~OpenCVVideoFileExport() override;

protected:
    void on_any_signal() override;

private:
    cv::VideoWriter m_writer;
    std::string m_openFilename;
    cv::Size m_openSize{};
};

// Writes filename + frame index + ".png" for each enabled scheduler tick.
class OpenCVPNGFileExport : public core::SimpleTaskNode,
                            public core::TaskRequirement_Connected,
                            public core::TaskInput_OnAnySignal {
public:
    static const char* getDescription() {
        return "Write sequentially numbered PNG images on scheduler signals while saving is enabled.";
    }

    core::DataLinkIn<OpenCVImageData> d_in;
    core::Params<std::string> p_filename;
    core::Params<bool> p_save;

    OpenCVPNGFileExport();

protected:
    void on_any_signal() override;

private:
    unsigned m_index = 0;
};

} // namespace assist::opencv::recorder
