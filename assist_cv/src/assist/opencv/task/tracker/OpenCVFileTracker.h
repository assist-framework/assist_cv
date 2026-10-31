#pragma once

#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/core/type/FileName.h>
#include <assist/core/type/Vec.h>

#include <vector>

namespace assist::opencv {

// One line of pixel coordinates per MRI frame, as in the historical tracker.
class OpenCVFileTracker final : public core::SimpleTaskNode,
                                public core::TaskInput_OnModification,
                                public core::TaskInput_OnTaskValidation {
public:
    core::Params<core::Filename> p_filename;
    core::Params<int> p_image_id;
    core::Params<int> p_shift;
    core::DataOut<std::vector<Vec2d>> d_out;

    OpenCVFileTracker();
    ~OpenCVFileTracker() override;
    void on_modification(core::TaskEvent_Modification *) override { execute(); }
    void on_validation(core::TaskEvent_TaskValidation *) override { execute(); }
    void execute();

    static const char * getDescription() {
        return "Read tracked 2D organ points from a frame-indexed text file";
    }

private:
    std::string m_loaded_filename;
    std::vector<std::vector<Vec2d>> m_frames;
};

} // namespace assist::opencv
