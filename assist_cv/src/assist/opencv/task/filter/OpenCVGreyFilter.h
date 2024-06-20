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


class OpenCVGreyFilter : public core::TaskNode {
public:
    SignalIn<core::RTEvent> d_scheduler;

    core::Params<bool> d_normalization;
    core::Params<bool> d_inverse;
    core::DataLinkOut<OpenCVImageData> d_image_out;
    core::DataLinkIn<OpenCVImageData> d_image_in;

    /*!
     * \fn OpenCVCropImage()
     * \brief Basic constructor
     *
     */
    OpenCVGreyFilter()
    : d_scheduler(initLink(&d_scheduler, "scheduler", "Scheduler"))
    , d_normalization(initParams(&d_normalization, false, "Normalization", "Normalize the output image"))
    , d_inverse(initParams(&d_inverse, false, "Inverse", "Inverse black and white"))
    , d_image_out(initLink(&d_image_out,"imageOut", "Image output"))
    , d_image_in(initLink(&d_image_in,"imageIn", "Image input"))
    {
        m_connected = false;

        installTask("execute",std::bind(&OpenCVGreyFilter::execute,this,std::placeholders::_1))
        .addRequirements(core::TaskRequirement_Connected::create({&d_image_out,&d_image_in}))
        .addInputs(core::TaskInput_OnAnyEvent::create({&d_scheduler}))
        .addInputs(core::TaskInput_OnTaskValidation::create())
        ;

        installTask("connection",std::bind(&OpenCVGreyFilter::connection,this,std::placeholders::_1))
        .addRequirements(core::TaskRequirement_Connected::create({&d_image_out,&d_image_in}))
        .addInputs(core::TaskInput_OnAnyEvent::create({&d_image_in}))
        .addInputs(core::TaskInput_OnTaskValidation::create())
        ;
    }

    void connection(core::TaskEvent *){
        m_connected = true;
    }

    std::string getImageType(int number) {
        int imgTypeInt = number % 8;
        std::string imgTypeString;

        switch (imgTypeInt) {
            case 0: imgTypeString = "8U"; break;
            case 1: imgTypeString = "8S"; break;
            case 2: imgTypeString = "16U"; break;
            case 3: imgTypeString = "16S"; break;
            case 4: imgTypeString = "32S"; break;
            case 5: imgTypeString = "32F"; break;
            case 6: imgTypeString = "64F"; break;
            default: imgTypeString = "User"; break;
        }

        int channels = (number / 8) + 1;
        std::stringstream type;
        type << "CV_" << imgTypeString << "C" << channels;

        return type.str();
    }


    void execute(core::TaskEvent *){
        OpenCVImageData image_out = d_image_out.beginEdit();
        OpenCVImageData image = d_image_in.getValue();

        cv::Mat image_mat;
        cv::Mat gray_image;
        image.asCVMat().copyTo(image_mat);
        gray_image.convertTo(gray_image, CV_64F);
        if(image_mat.empty()){
            if(m_connected)
            {
                m_connected = false;
                std::cout <<"Error : OpenCVGreyFilter input image is empty" << std::endl;
            }
            image_out.asCVMat() = image_mat;
        }
        else {

            if (image_mat.channels() == 3) {
                cv::cvtColor(image_mat, gray_image, cv::COLOR_BGR2GRAY);
                cv::Mat image_gray_invert;
                cv::Mat image_gray_invert_normalization;
                cv::Mat image_gray_normalization;
                cv::bitwise_not(gray_image, image_gray_invert);
                double minVal, maxVal;
                cv::minMaxLoc(image_gray_invert, &minVal, &maxVal);
                image_gray_invert.convertTo(image_gray_invert_normalization, CV_8U, 255.0 / (maxVal - minVal), -minVal * 255.0 / (maxVal - minVal));
                cv::minMaxLoc(gray_image, &minVal, &maxVal);
                gray_image.convertTo(image_gray_normalization, CV_8U, 255.0 / (maxVal - minVal), -minVal * 255.0 / (maxVal - minVal));
                if(d_inverse.getValue()){
                    if(d_normalization.getValue()){
                        image_out.asCVMat() = image_gray_invert_normalization;
                    }
                    else{
                        image_out.asCVMat() = image_gray_invert;
                    }
                }
                else{
                    if(d_normalization.getValue()){
                        image_out.asCVMat() = image_gray_normalization;
                    }
                    else{
                        image_out.asCVMat() = gray_image;
                    }
                }
            }
            else {
                if(m_connected)
                {
                    int imgType = image_mat.type();
                    std::string imgTypeString = getImageType(imgType);
                    std::cout << "The image is not in BGR format" << std::endl;
                    std::cout << "Image type: " << imgTypeString << std::endl;
                    m_connected = false;
                }

            }

        }
        d_image_out.setValue(image_out);
        d_image_out.endEdit();
    }

private:
    bool m_connected;
};
}

