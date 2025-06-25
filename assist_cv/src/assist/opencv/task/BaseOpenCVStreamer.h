#pragma once
#include <assist/opencv/data/BaseOpenCVData.h>
#include <assist/core/components/RTScheduler.h>
#include "assist/opencv/task/BaseOpenCVFilter.h"

namespace assist::opencv::streamer {

/*!
 * \class BaseOpenCVStreamer
 * \brief Abstract class for streaming images from different sources
 */
class BaseOpenCVStreamer : public core::TaskNode {
public:
    SignalIn<TaskEvent_Any> d_scheduler;
    core::DataOut<OpenCVImageData> d_image;
    core::DataOut<Vec2u> d_resolution;

    /*!
     * \fn BaseOpenCVStreamer()
     * \brief Basic constructor
     */
    BaseOpenCVStreamer()
    : d_scheduler(initSignal(&d_scheduler, "scheduler", "Scheduler"))
    , d_image(initDataOut(&d_image,"image", "Image"))
    , d_resolution(initDataOut(&d_resolution, "resolution", "Image resolution"))
    {

        installTask("update",std::bind(&BaseOpenCVStreamer::update,this,std::placeholders::_1))
//            .addRequirements(core::TaskRequirement_Connected::create({&d_scheduler, &d_scheduler, &d_resolution})
            .addInputs(core::TaskInput_OnSignal::create({&d_scheduler}))
            .addInputs(core::TaskInput_OnTaskValidation::create())
        ;


    }

    /*!
     * \fn update()
     * \brief update function
     */
    virtual void update(core::TaskEvent *) {

        cv::Mat & imgData = d_image.beginEdit().asCVMat();
        if (imgData.rows != 0)
        {
            decodeImage(imgData);
            d_image.endEdit();
            if ((int) d_resolution.getValue()[0] != imgData.cols ||
                (int) d_resolution.getValue()[1] != imgData.rows)
                d_resolution.setValue(Vec2i(imgData.cols,imgData.rows));
        }
    }

protected:
    virtual void decodeImage(cv::Mat & /*img*/) = 0;

};

}
