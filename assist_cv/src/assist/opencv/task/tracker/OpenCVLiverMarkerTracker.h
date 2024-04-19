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
#include <chrono>

#include <assist/opencv/task/BaseOpenCVFilter.h>
#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>
#include <assist/core/ObjectFactory.h>


namespace assist::opencv::LiverMarkerTracker {


class OpenCVLiverMarkerTracker : public core::TaskNode {
public:
    SignalIn<core::TaskEvent_Any> d_scheduler;
    core::DataLinkOut<OpenCVImageData> d_image_out;
    core::DataLinkOut<OpenCVImageData> d_image_threshold_out;
    core::DataLinkIn<OpenCVImageData> d_image_in;
    core::DataLinkIn<Vec2d> d_windows_area;
    core::DataLinkIn<double> d_windows_size;
    core::DataLinkIn<Vec2d> d_windows_intensity;

    /*!
     * \fn OpenCVCropImage()
     * \brief Basic constructor
     *
     */
    OpenCVLiverMarkerTracker()
    : d_scheduler(initLink(&d_scheduler, "scheduler", "Scheduler"))
    , d_windows_area(initLink(&d_windows_area, "Area", "Min and max of area of the markers that will be targeting"))
    , d_windows_size(initLink(&d_windows_size, "Size", "Max of size of the markers that will be targeting"))
    , d_windows_intensity(initLink(&d_windows_intensity, "Intensity", "Min and max of the intensity for the markers"))
    , d_image_out(initLink(&d_image_out,"imageOut", "Image output"))
    , d_image_threshold_out(initLink(&d_image_threshold_out,"threshold", "Image output"))
    , d_image_in(initLink(&d_image_in,"imageIn", "Image input"))
    {

        installTask("execute",std::bind(&OpenCVLiverMarkerTracker::execute,this,std::placeholders::_1))
        .addRequirements(core::TaskRequirement_Connected::create({&d_image_out,&d_image_in}))
        .addInputs(core::TaskInput_OnAnyEvent::create({&d_scheduler}))
        .addInputs(core::TaskInput_OnTaskValidation::create())
        ;
    }

    void execute(core::TaskEvent *){

        double min = 7.5;
        double max = 12.5;
        double max_size = 100;
        double lowThreshold = 250;
        double highThreshold = 254;

        if (d_windows_area.isConnected()){
            Vec2d windows = d_windows_area.getValue();
            if((windows[0]!=0) or (windows[1]!=0)){
                min = windows[0];
                max = windows[1];
            }
        }
        if (d_windows_size.isConnected()){
            if(d_windows_size.getValue()!= 0){
                max_size = d_windows_size.getValue();
            }
        }

        if (d_windows_intensity.isConnected()){
            Vec2d windows = d_windows_intensity.getValue();
            if((windows[0]!=0) or (windows[1]!=0)){
                if (windows[1]<255){
                    lowThreshold = windows[0];
                    highThreshold = windows[1];
                }
                else{
                    lowThreshold = windows[0];
                    highThreshold = 254;
                }
            }
        }
        OpenCVImageData image_out = d_image_out.beginEdit();
        OpenCVImageData image = d_image_in.getValue();
        cv::Mat image_mat;
        image.asCVMat().copyTo(image_mat);

        cv::Mat edges;
        cv::Canny(image_mat, edges, lowThreshold, highThreshold);
        if (d_image_threshold_out.isConnected()){
            OpenCVImageData image_out_threshold = d_image_threshold_out.beginEdit();
            image_out_threshold.asCVMat() = edges;
            d_image_threshold_out.setValue(image_out_threshold);
            d_image_threshold_out.endEdit();
        }

        std::vector<std::vector<cv::Point>> contours;
        std::vector<cv::Vec4i> hierarchy;
        cv::findContours(edges, contours, hierarchy, cv::RETR_CCOMP, cv::CHAIN_APPROX_SIMPLE );
        cv::Mat contourImage = cv::Mat::zeros(edges.size(), CV_8UC3);
        for (size_t i = 0; i < contours.size(); i++) {
            cv::Rect r= cv::boundingRect(contours[i]);
            if(hierarchy[i][2]<0){
                double area = cv::contourArea(contours[i]);
                if ((area<max) and (area>min)){
                    double area_2 = (r.width) * (r.height);
                    if(area_2 < max_size){
                        rectangle(image_mat,cv::Point(r.x-10,r.y-10), cv::Point(r.x+r.width+10,r.y+r.height+10), cv::Scalar(0,0,255),2,8,0);
                    }
                }
            }
        }

        image_out.asCVMat() = image_mat;
        d_image_out.setValue(image_out);
        d_image_out.endEdit();
    }
};
}

