#pragma once

#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/opencv/data/OpenCVImageData.h>
#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>

namespace assist::opencv {

/*!
* \class BaseOpenCVFilter
* \brief Abstract base class for OpenCV filters. Inherit from this to implement custom filters.
*/
class BaseOpenCVFilter : public core::SimpleTaskNode
                       , public core::TaskRequirement_Connected
                       , public core::TaskRequirement_DataValid
                       , public core::TaskInput_OnModification
                       , public core::TaskInput_OnTaskValidation {
public:
    core::DataLinkIn<OpenCVImageData> d_imageIn;
    core::DataOut<OpenCVImageData> d_imageOut;

    BaseOpenCVFilter()
        : d_imageIn(_init("in", "Input image to process (connect a source image or a preceding filter output)"))
        , d_imageOut(_init("out", "Processed image (connect to the next filter or an image consumer)"))
    {
        addRequirementsConnected({&d_imageIn});
        addRequirementsDataValid({&d_imageIn});
        addInputModification({&d_imageIn});
    }

    ~BaseOpenCVFilter() override { get_modification_policy().delInput(&d_imageIn); }

protected:
    void on_modification(core::TaskEvent_Modification *) override {
        execute();
    }

    void on_validation(core::TaskEvent_TaskValidation *) override {
        execute();
    }

    void execute() {
        const image::BaseImageData & image = d_imageIn.getValue();
        if (image.empty()) return;

        if (const OpenCVImageData * cv_image = dynamic_cast<const OpenCVImageData*>(&image)) {
            apply(cv_image->asCVMat(), d_imageOut.beginEdit().asCVMat());
            d_imageOut.endEdit();
        } else {
            m_local_copy.copyFrom(image);
            apply(m_local_copy.asCVMat(), d_imageOut.beginEdit().asCVMat());
            d_imageOut.endEdit();
        }
    }

    virtual void apply(const cv::Mat & imageFrom, cv::Mat & imageDest) = 0;

private:
    OpenCVImageData m_local_copy;
};

} // namespace assist::opencv
