#pragma once

#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/image/data/ImageTransform.h>

namespace assist::opencv {

// Map DICOM pixel coordinates to the image plane in patient/world coordinates.
class OpenCV2D3DConverter final : public core::SimpleTaskNode,
                                    public core::TaskRequirement_Connected,
                                    public core::TaskInput_OnModification,
                                    public core::TaskInput_OnTaskValidation {
public:
    core::DataLinkIn<std::vector<Vec2d>> d_input;
    core::DataLinkIn<image::ImageTransform> d_transform;
    core::DataOut<std::vector<Vec3d>> d_output;

    OpenCV2D3DConverter();
    ~OpenCV2D3DConverter() override;
    void on_modification(core::TaskEvent_Modification *) override { execute(); }
    void on_validation(core::TaskEvent_TaskValidation *) override { execute(); }
    void execute();

    static const char * getDescription() {
        return "Convert tracked DICOM pixels to 3D patient-space points";
    }
};

} // namespace assist::opencv
