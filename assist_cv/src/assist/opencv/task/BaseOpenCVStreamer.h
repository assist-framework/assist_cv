#pragma once
#include "assist/core/model/tasks/TaskInputs.h"
#include <assist/opencv/data/BaseOpenCVData.h>
#include <assist/opencv/data/OpenCVImageData.h>
#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/core/model/tasks/TaskRequirements.h>

namespace assist::opencv::streamer {

/*!
 * \class BaseOpenCVStreamer
 * \brief Abstract class for streaming images from different sources
 */
class BaseOpenCVStreamer : public core::SimpleTaskNode
                         , public core::TaskRequirement_Connected
                         , public core::TaskInput_OnAnySignal
                         , public core::TaskInput_OnTaskValidation {
public:
    core::DataOut<OpenCVImageData> d_image;
    core::DataOut<Vec2u> d_resolution;

    BaseOpenCVStreamer()
    : core::TaskInput_OnAnySignal("scheduler","scheduler runnin the streamer")
    , d_image(_init("image", "Image output for streaming"))
    , d_resolution(_init("resolution", "Image resolution (width, height)"))
    {}

protected:

    void on_validation(core::TaskEvent_TaskValidation *) override {
        // Explicit scheduler connections own frame advancement. Validation may
        // run in the same simulation step and must not consume a second frame.
        if (signal_onAnySignal.getConnectectedSignals().empty())
            on_any_signal();
    }

    //-----------------------------------------------------------------
    // Called on scheduler signal
    //-----------------------------------------------------------------
    void on_any_signal() override
    {
        cv::Mat & imgData = d_image.beginEdit().asCVMat();
        decodeImage(imgData);
        d_image.endEdit();
        d_resolution.setValue(Vec2i(imgData.cols, imgData.rows));
    }

    virtual void decodeImage(cv::Mat & /*img*/) = 0;
};

} // namespace assist::opencv::streamer
