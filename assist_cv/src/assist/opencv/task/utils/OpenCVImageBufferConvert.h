#pragma once

#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/core/model/tasks/TaskInputs.h>
#include <assist/core/model/tasks/TaskRequirements.h>
#include <assist/opencv/data/OpenCVImageData.h>
#include <assist/image/data/ImageData.h>

namespace assist::opencv::utils {

/** OpenCV-to-ASSIST-image typed adapter, preserving channel and pixel type. */
class OpenCVToImageBuffer : public core::SimpleTaskNode,
                            public core::TaskRequirement_Connected,
                            public core::TaskInput_OnModification,
                            public core::TaskInput_OnTaskValidation {
public:
    static const char* getDescription() {
        return "Convert OpenCV image pixels into native Assist BufferImageData while preserving channels and pixel type.";
    }

    core::DataLinkIn<OpenCVImageData> d_image;
    core::DataOut<image::BufferImageData> d_buffer;
    OpenCVToImageBuffer();

protected:
    void on_modification(core::TaskEvent_Modification*) override;
    void on_validation(core::TaskEvent_TaskValidation*) override;

private:
    void convert();
};

/** ASSIST-image-to-OpenCV typed adapter, preserving signed pixel values. */
class ImageBufferToOpenCV : public core::SimpleTaskNode,
                            public core::TaskRequirement_Connected,
                            public core::TaskInput_OnModification,
                            public core::TaskInput_OnTaskValidation {
public:
    static const char* getDescription() {
        return "Convert a native Assist BufferImageData frame into an OpenCV image while preserving channels and pixel type.";
    }

    core::DataLinkIn<image::BufferImageData> d_buffer;
    core::DataOut<OpenCVImageData> d_image;
    ImageBufferToOpenCV();

protected:
    void on_modification(core::TaskEvent_Modification*) override;
    void on_validation(core::TaskEvent_TaskValidation*) override;

private:
    void convert();
};

} // namespace assist::opencv::utils
