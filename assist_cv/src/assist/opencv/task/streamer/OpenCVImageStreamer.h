#pragma once

#include "assist/core/model/TaskNode.h"
#include <assist/core/type/RigidTypes.h>
#include <assist/core/model/Base.h>
#include <assist/core/model/TaskPolicy.h>
#include <opencv2/calib3d.hpp>
#include <assist/core/type/Mat.h>
#include <assist/core/type/Vec.h>
#include <assist/opencv/data/OpenCVImageData.h>
#include <assist/core/components/RTScheduler.h>
#include <chrono>

#include <assist/opencv/task/BaseOpenCVFilter.h>
#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>
#include <assist/core/ObjectFactory.h>

//#include <sofa/helper/system/FileRepository.h>
#include <assist/core/type/FileName.h>

namespace assist::opencv::streamer {


/*!
 * \class OpenCVImageStreamer
 * \brief Abstract class for streaming images from different sources
 */
class OpenCVImageStreamer : public core::TaskNode {
public:
    SignalIn<core::RTEvent> d_scheduler;
    core::DataLinkOut<OpenCVImageData> d_image_out;
    core::DataLinkIn<Filename> d_filename;

    /*!
     * \fn OpenCVImageStreamer()
     * \brief Basic constructor
     */
    OpenCVImageStreamer()
    : d_scheduler(initLink(&d_scheduler, "scheduler", "Scheduler"))
    , d_image_out(initLink(&d_image_out,"imageOut", "Image output"))
    , d_filename(initLink(&d_filename,"Filename", "Name of your file"))
    {

        installTask("update",std::bind(&OpenCVImageStreamer::update,this,std::placeholders::_1))
        .addRequirements(core::TaskRequirement_Connected::create({&d_image_out,&d_filename}))
        .addInputs(core::TaskInput_OnAnyEvent::create({&d_scheduler}))
        .addInputs(core::TaskInput_OnTaskValidation::create())
        ;
    }

    /*!
     * \fn update()
     * \brief update function
     */
    virtual void update(core::TaskEvent *) {
        cv::Mat image;
        Filename fn = d_filename.getValue();
        OpenCVImageData image_out = d_image_out.beginEdit();
        image = cv::imread(fn);
        image_out.asCVMat() = image;
        d_image_out.setValue(image_out);
        d_image_out.endEdit();
    }
};
}

