#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/core/model/tasks/TaskRequirements.h>
#include <assist/core/type/Vec.h>
#include <assist/opencv/data/OpenCVImageData.h>
#include <assist/opencv/task/BaseOpenCVTracker.h>

#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>
#include <vector>

namespace assist::opencv {

class OpenCVTrackerDebug : public core::SimpleTaskNode
                         , public core::TaskRequirement_Connected
                         , public core::TaskRequirement_DataValid
                         , public core::TaskInput_OnModification
                         , public core::TaskInput_OnTaskValidation {
public:
    static const char* getDescription() {
        return "Overlay tracked image-point positions as debug markers on an input image.";
    }

    core::DataLinkIn<OpenCVImageData> d_imageIn;
    core::DataLinkOut<OpenCVImageData> d_imageOut;
    core::DataLinkIn<std::vector<Vec2i>> d_in;

    OpenCVTrackerDebug()
        : d_imageIn(_init("image", "Input image for tracker visualization"))
        , d_imageOut(_init("debugImage", "Output image with tracker debug circles"))
        , d_in(_init("in", "2D tracked point locations in image pixel coordinates"))
    {
        addRequirementsConnected({&d_imageIn, &d_imageOut, &d_in});
        addRequirementsDataValid({&d_imageIn});
        addInputModification({&d_imageIn, &d_in});
    }

protected:
    //-----------------------------------------------------------------
    // Executed when input image or positions are modified
    //-----------------------------------------------------------------
    void on_modification(core::TaskEvent_Modification *) override {
        execute();
    }

    //-----------------------------------------------------------------
    // Executed on task validation (same behaviour)
    //-----------------------------------------------------------------
    void on_validation(core::TaskEvent_TaskValidation *) override {
        execute();
    }

    //-----------------------------------------------------------------
    // Core processing
    //-----------------------------------------------------------------
    void execute() {
        const std::vector<Vec2i> & in = d_in.getValue();
        const cv::Mat & in_image = d_imageIn.getValue().asCVMat();
        cv::Mat & out_image = d_imageOut.beginEdit().asCVMat();
        in_image.copyTo(out_image);

        for (size_t i = 0; i < in.size(); i++) {
            cv::Point2f p(in[i][0], in[i][1]);
            if (p.x >= 0 && p.x < out_image.cols && p.y >= 0 && p.y < out_image.rows)
                cv::circle(out_image, p, 2, cv::Scalar(255, 0, 0));
        }

        d_imageOut.endEdit();
    }
};

} // namespace assist::opencv
