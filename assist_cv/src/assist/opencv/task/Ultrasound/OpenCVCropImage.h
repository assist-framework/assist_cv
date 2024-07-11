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

namespace assist::opencv::Ultrasound {


/*!
 * \class OpenCVCropImage
 * \brief Abstract class for streaming images from different sources
 */
class OpenCVCropImage : public core::TaskNode {
public:
    SignalIn<core::RTEvent> d_scheduler;
    core::DataLinkIn<OpenCVImageData> d_image_in;
    core::DataLinkIn<Vec2u> d_firstpoint;
    core::DataLinkIn<Vec2u> d_secondpoint;
    core::DataLinkOut<OpenCVImageData> d_image_out;

    /*!
     * \fn OpenCVCropImage()
     * \brief Basic constructor
     */
    OpenCVCropImage()
        : d_scheduler(initLink(&d_scheduler, "scheduler", "Scheduler"))
        , d_image_in(initLink(&d_image_in,"imageIn", "Image input"))
        , d_firstpoint(initLink(&d_firstpoint, "First Point","Resolution"))
        , d_secondpoint(initLink(&d_secondpoint, "Second Point","Resolution"))
        , d_image_out(initLink(&d_image_out,"imageOut", "Image output"))
    {

        installTask("update",std::bind(&OpenCVCropImage::update,this,std::placeholders::_1))
                .addRequirements(core::TaskRequirement_Connected::create({&d_image_out,&d_image_in,&d_firstpoint,&d_secondpoint}))
                .addInputs(core::TaskInput_OnAnyEvent::create({&d_scheduler}))
                .addInputs(core::TaskInput_OnTaskValidation::create())
                ;
    }

    /*!
     * \fn update()
     * \brief update function
     */
    virtual void update(core::TaskEvent *) {
        OpenCVImageData image_In = d_image_in.getValue();
        Vec2i first_point = d_firstpoint.getValue();
        Vec2i second_point = d_secondpoint.getValue();

        cv::Mat & matImageIn = image_In.asCVMat();

        OpenCVImageData image_Out = d_image_out.beginEdit();
        cv::Mat matImageOut;
        matImageIn.copyTo(matImageOut);
        int m1 = first_point[0];
        int n1 = first_point[1];
        int m2 = second_point[0];
        int n2 = second_point[1];

        if(n2>matImageOut.size().height){
            n2 = matImageOut.size().height;
            if(n1>matImageOut.size().height){
                n1 = matImageOut.size().height  ;
            }
        }
        if(m2>matImageOut.size().width){
            m2 = matImageOut.size().width;
            if(m1>matImageOut.size().width){
                m1 = matImageOut.size().width  ;
            }
        }
        cv::Rect roiRect(m1, n1, m2 - m1, n2 - n1);


        if((m1<m2) and (n1<n2)){

            if((roiRect.size().width < matImageOut.size().width) and (roiRect.size().height < matImageOut.size().height)){
                cv::Mat roiImage = matImageOut(roiRect).clone();
                image_Out.asCVMat() = roiImage;
                d_image_out.setValue(image_Out);
                d_image_out.endEdit();
            }
            else if (roiRect.size().height < matImageOut.size().height) {
                cv::Rect roiRect2(m1, n1, matImageOut.size().width, n2 - n1);
                cv::Mat roiImage = matImageOut(roiRect2).clone();
                image_Out.asCVMat() = roiImage;
                d_image_out.setValue(image_Out);
                d_image_out.endEdit();
            }
            else if (roiRect.size().width < matImageOut.size().width) {
                cv::Rect roiRect2(m1, n1, m2-m1, matImageOut.size().height);
                cv::Mat roiImage = matImageOut(roiRect2).clone();
                image_Out.asCVMat() = roiImage;
                d_image_out.setValue(image_Out);
                d_image_out.endEdit();
            }
            else{
                image_Out.asCVMat() = matImageOut;
                d_image_out.setValue(image_Out);
                d_image_out.endEdit();
            }
        }
        else{
            image_Out.asCVMat() = matImageOut;
            d_image_out.setValue(image_Out);
            d_image_out.endEdit();
        }
    }
};
}

