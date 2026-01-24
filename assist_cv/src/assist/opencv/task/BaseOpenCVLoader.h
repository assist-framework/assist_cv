#pragma once
#include <assist/opencv/data/BaseOpenCVData.h>
#include "assist/opencv/task/BaseOpenCVFilter.h"
#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/core/model/tasks/TaskRequirements.h>

namespace assist::opencv::loader {

/*!
 * \class BaseOpenCVLoader
 * \brief Abstract class for loading images from different sources
 */
class BaseOpenCVLoader : public core::SimpleTaskNode
                       , public core::TaskRequirement_Connected
                       , public core::TaskInput_OnTaskValidation
                       , public core::TaskInput_OnModification {
public:
    core::DataLinkOut<OpenCVImageData> d_image;
    core::DataOut<Vec2u> d_resolution;

    BaseOpenCVLoader()
        : d_image(_init("image", "Image output link"))
        , d_resolution(_init("resolution", "Image resolution (width, height)"))
    {
        addRequirementsConnected({&d_image});
    }

protected:

    //-----------------------------------------------------------------
    // Called when task validation occurs
    //-----------------------------------------------------------------
    void on_validation(core::TaskEvent_TaskValidation *) override
    {
        cv::Mat & imgData = d_image.beginEdit().asCVMat();
        decodeImage(imgData);
        d_image.endEdit();

        const auto & res = d_resolution.getValue();
        if ((int)res[0] != imgData.cols || (int)res[1] != imgData.rows)
            d_resolution.setValue(Vec2i(imgData.cols, imgData.rows));
    }

    virtual void decodeImage(cv::Mat & /*img*/) = 0;
};

} // namespace assist::opencv::loader
