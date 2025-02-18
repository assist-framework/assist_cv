#pragma once
#include <assist/opencv/data/BaseOpenCVData.h>
#include "assist/opencv/task/BaseOpenCVFilter.h"

namespace assist::opencv::loader {

/*!
 * \class BaseOpenCVLoader
 * \brief Abstract class for streaming images from different sources
 */
class BaseOpenCVLoader : public core::TaskNode {
public:
    core::DataLinkOut<OpenCVImageData> d_image;
    core::DataOut<Vec2u> d_resolution;

	/*!
     * \fn BaseOpenCVLoader()
	 * \brief Basic constructor
	 */
    BaseOpenCVLoader()
    : d_image(initLink(&d_image,"image", "Image"))
    , d_resolution(initDataOut(&d_resolution, "resolution", "Image resolution"))
    {

        m_localTask = installTask("update",std::bind(&BaseOpenCVLoader::update,this,std::placeholders::_1))
        .addRequirements(core::TaskRequirement_Connected::create({&d_image}))
        .addInputs(core::TaskInput_OnTaskValidation::create())
        ;
    }

	/*!
	 * \fn update()
	 * \brief update function
	 */
    virtual void update(core::TaskEvent *) {
        cv::Mat & imgData = d_image.beginEdit().asCVMat();
        decodeImage(imgData);
        d_image.endEdit();

        if ((int) d_resolution.getValue()[0] != imgData.cols ||
            (int) d_resolution.getValue()[1] != imgData.rows)
            d_resolution.setValue(Vec2i(imgData.cols,imgData.rows));

    }

protected:
    virtual void decodeImage(cv::Mat & /*img*/) = 0;
    LocalTask::SPtr m_localTask;
};

}
