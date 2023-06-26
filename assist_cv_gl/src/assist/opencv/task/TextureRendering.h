#pragma once
#include <assist/image/data/ImageData.h>
#include <assist/opencv/data/BaseOpenCVData.h>

#include <assist/core/model/TaskNode.h>
#include "assist/opencv/task/BaseOpenCVStreamer.h"



namespace assist::opencv
{


class TextureRendering : public core::TaskNode {
public:

    core::DataLinkIn<OpenCVImageData> d_inputImage;
    core::DataLinkIn<CornersData> d_corners;

    TextureRendering()
        : d_inputImage(initLink(&d_inputImage, "inputImage", "inputImage"))
        , d_corners(initLink(&d_corners,"corners", "Image position corners"))

    {
        installTask(std::bind(&TextureRendering::execute,this))
                .addRequirements<core::TaskRequirement_Connected>({&d_inputImage})
                .addInputs<core::TaskInput_OnEvent<core::TaskEvent_Modification> >({&d_inputImage})
                .addInputs<core::TaskInput_OnTaskValidation >();

    }

    void execute() {

    }




};

}
