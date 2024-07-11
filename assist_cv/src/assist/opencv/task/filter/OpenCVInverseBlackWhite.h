#pragma once

#include "assist/core/model/TaskNode.h"
#include <assist/core/type/RigidTypes.h>
#include <assist/core/model/Base.h>
#include <assist/core/model/TaskPolicy.h>
#include <opencv2/calib3d.hpp>
#include <chrono>


#include "assist/core/model/TaskNode.h"
#include <assist/core/type/RigidTypes.h>
#include <assist/core/model/Base.h>
#include <assist/core/model/TaskPolicy.h>
#include <opencv2/calib3d.hpp>
#include <assist/core/type/Mat.h>
#include <assist/core/type/Vec.h>
#include <assist/opencv/data/OpenCVImageData.h>

#include <assist/opencv/task/BaseOpenCVFilter.h>
#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>
#include <assist/core/ObjectFactory.h>
#include <assist/core/components/RTScheduler.h>

namespace assist::opencv::filter {


class OpenCVInverseBlackWhite : public core::TaskNode {
public:
    SignalIn<core::RTEvent> d_scheduler;
    core::DataLinkOut<OpenCVImageData> d_image_out;
    core::DataLinkIn<OpenCVImageData> d_image_in;
    /*!
     * \fn OpenCVCropImage()
     * \brief Basic constructor
     *
     */
    OpenCVInverseBlackWhite()
        : d_scheduler(initLink(&d_scheduler, "scheduler", "Scheduler"))
        , d_image_out(initLink(&d_image_out,"imageOut", "Image output"))
        , d_image_in(initLink(&d_image_in,"imageIn", "Image input"))
    {
        connected = false;

        installTask("execute",std::bind(&OpenCVInverseBlackWhite::execute,this,std::placeholders::_1))
                .addRequirements(core::TaskRequirement_Connected::create({&d_image_out,&d_image_in}))
                .addInputs(core::TaskInput_OnAnyEvent::create({&d_scheduler}))
                .addInputs(core::TaskInput_OnTaskValidation::create())
                ;

        installTask("connection",std::bind(&OpenCVInverseBlackWhite::connection,this,std::placeholders::_1))
                .addRequirements(core::TaskRequirement_Connected::create({&d_image_out,&d_image_in}))
                .addInputs(core::TaskInput_OnAnyEvent::create({&d_image_in}))
                .addInputs(core::TaskInput_OnTaskValidation::create())
                ;
    }

    void connection(core::TaskEvent *){
        connected = true;
    }

    void execute(core::TaskEvent *){
        OpenCVImageData image_out = d_image_out.beginEdit();
        OpenCVImageData image = d_image_in.getValue();

        cv::Mat image_mat;
        cv::Mat gray_image;
        image.asCVMat().copyTo(image_mat);
        gray_image.convertTo(gray_image, CV_64F);
        if(image_mat.empty()){
            image_out.asCVMat() = image_mat;
        }
        else {
            if (image_mat.channels() == 3) {
                cv::cvtColor(image_mat, gray_image, cv::COLOR_BGR2GRAY);
                cv::Mat image_gray_invert;
                cv::bitwise_not(gray_image, image_gray_invert);
                double minVal, maxVal;
                cv::minMaxLoc(image_gray_invert, &minVal, &maxVal);
                image_gray_invert.convertTo(image_gray_invert, CV_8U, 255.0 / (maxVal - minVal), -minVal * 255.0 / (maxVal - minVal));
                image_out.asCVMat() = image_gray_invert;
            }
            else {
                if(connected)
                {
                    std::cout << "The image is not in BGR format" << std::endl;
                    connected = false;
                }

            }

        }
        d_image_out.setValue(image_out);
        d_image_out.endEdit();
    }
private :
    bool connected = false;
};
}

