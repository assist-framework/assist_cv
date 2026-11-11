#pragma once

#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/core/model/tasks/TaskInputs.h>
#include <assist/core/type/FileName.h>
#include <assist/opencv/data/OpenCVImageData.h>

namespace assist::opencv::loader {

/**
 * Standalone Assist-native file producer for the existing assist_cv chain.
 * Unlike the legacy OpenCVImageLoader, this exposes a DataOut, so consumers
 * can connect directly without a separate image-data storage node.
 */
class OpenCVImageFileSource final : public core::SimpleTaskNode,
                                    public core::TaskInput_OnModification,
                                    public core::TaskInput_OnTaskValidation {
public:
    core::Params<core::Filename> p_filename;
    core::DataOut<OpenCVImageData> d_image;

    OpenCVImageFileSource();
    ~OpenCVImageFileSource() override { get_modification_policy().delInput(&p_filename); }
    void on_modification(core::TaskEvent_Modification*) override;
    void on_validation(core::TaskEvent_TaskValidation*) override;
    void execute();

    static const char* getDescription() {
        return "Native OpenCV image producer with a direct typed Assist image output";
    }
};

/**
 * Select either a recorded frame or an externally scheduled live frame.
 * This node never requests a camera capture: acquisition is exclusively
 * controlled by the upstream camera streamer's scheduler signal.
 * Both outputs are normalized to OpenCV BGR(A) for color segmentation.
 */
class OpenCVImageSourceSwitch final : public core::SimpleTaskNode,
                                      public core::TaskInput_OnModification,
                                      public core::TaskInput_OnTaskValidation {
public:
    core::DataLinkIn<OpenCVImageData> l_recorded;
    core::DataLinkIn<OpenCVImageData> l_live;
    core::Params<bool> p_use_live;
    core::Params<bool> p_live_rgb;
    core::DataOut<OpenCVImageData> d_image;

    OpenCVImageSourceSwitch();
    ~OpenCVImageSourceSwitch() override;

    void on_modification(core::TaskEvent_Modification*) override;
    void on_validation(core::TaskEvent_TaskValidation*) override;
    void execute();

    static const char* getDescription() {
        return "Select recorded or explicitly scheduled live OpenCV frames without acquiring hardware";
    }
};

} // namespace assist::opencv::loader
