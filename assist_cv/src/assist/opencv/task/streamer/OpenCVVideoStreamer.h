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
 * \class OpenCVVideoStreamer
 * \brief Abstract class for streaming images from different sources
 */
class OpenCVVideoStreamer : public core::TaskNode {
public:
    SignalIn<core::RTEvent> d_scheduler;
    core::DataLinkOut<OpenCVImageData> d_image_out;
    core::DataLinkIn<Filename> d_filename;

    /*!
     * \fn OpenCVVideoStreamer()
     * \brief Basic constructor
     */
    OpenCVVideoStreamer()
        : d_scheduler(initLink(&d_scheduler, "scheduler", "Scheduler"))
        , d_image_out(initLink(&d_image_out,"imageOut", "Image output"))
        , d_filename(initLink(&d_filename,"Filename", "Name of your file"))
    {
        isstreaming = true;
        update_filename = false;

        installTask("update",std::bind(&OpenCVVideoStreamer::update,this,std::placeholders::_1))
                .addRequirements(core::TaskRequirement_Connected::create({&d_image_out,&d_filename}))
                .addInputs(core::TaskInput_OnAnyEvent::create({&d_scheduler}))
                .addInputs(core::TaskInput_OnTaskValidation::create())
                ;

        installTask("stream",std::bind(&OpenCVVideoStreamer::stream,this,std::placeholders::_1))
                .addRequirements(core::TaskRequirement_Connected::create({&d_image_out,&d_filename}))
                .addInputs(core::TaskInput_OnAnyEvent::create({&d_filename}))
                ;
    }
    void stream(core::TaskEvent *){
        isstreaming = true;
        update_filename = true;
    }

    /*!
     * \fn update()
     * \brief update function
     */
    virtual void update(core::TaskEvent *) {
        cv::Mat image;
        OpenCVImageData image_out = d_image_out.beginEdit();
        if(isstreaming){
            Filename fn = d_filename.getValue();
            cap.open(fn);
            isstreaming = false;
        }
        if (!cap.isOpened()) {
            if(update_filename){
                update_filename = false;
                list_image.clear();
                std::cerr << "Error: Could not open video file." << std::endl;
            }
        }
        else{
            cap >> image;
            if(not (image.empty())){
                image_out.asCVMat() = image;
                list_image.push_back(image);
            }
            else{
                if(i<list_image.size()){
                    image_out.asCVMat() = list_image[i];
                    i++;
                }
                else{
                    i = 0;
                }
            }

        }
        d_image_out.setValue(image_out);
        d_image_out.endEdit();
    }
private :
    size_t i;
    double isstreaming;
    bool update_filename;
    std::vector<cv::Mat> list_image;
    cv::VideoCapture cap;
};
}
