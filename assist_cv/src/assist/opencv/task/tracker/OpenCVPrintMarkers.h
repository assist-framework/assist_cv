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

namespace assist::opencv::LiverMarkerTracker {

void drawStar(cv::Mat &image, cv::Point center, int size, cv::Scalar color, int starNumber) {
    std::vector<cv::Point> points;
    for (int i = 0; i < 10; ++i) {
        double angle = i * CV_PI / 5.0;
        double radius = (i % 2 == 0) ? size : size / 2.5;
        points.push_back(center + cv::Point(cv::Point2f(radius * cos(angle), radius * sin(angle))));
    }
    for (int i = 0; i < 10; ++i) {
        cv::line(image, points[i], points[(i + 2) % 10], color, 2);
    }

    cv::putText(image, std::to_string(starNumber), center+cv::Point(50,0), cv::FONT_HERSHEY_SIMPLEX, 1.0, color, 2);
}

class OpenCVPrintMarkers : public core::TaskNode {
public:

    SignalIn<core::RTEvent> d_scheduler;
    core::DataLinkIn<std::vector<Vec2i> > d_real_markers;
    core::DataLinkIn<std::vector<Vec2i> > d_tracker_markers;
    core::DataLinkIn<OpenCVImageData> d_image_in;
    core::DataLinkOut<OpenCVImageData> d_image_out;

    /*!
     * \brief Basic constructor
     *
     */
    OpenCVPrintMarkers()
    : d_scheduler(initLink(&d_scheduler, "scheduler", "Scheduler"))
    , d_real_markers(initLink(&d_real_markers,"Real Markers", "std::<Vec2i>> which contains all the position of the markers"))
    , d_tracker_markers(initLink(&d_tracker_markers,"Tracker Markers", "std::<Vec2i>> given by the tracker"))
    , d_image_in(initLink(&d_image_in,"imageIn", "Image from the tracker"))

    , d_image_out(initLink(&d_image_out,"imageOut", "Image output"))
    {

        installTask("execute",std::bind(&OpenCVPrintMarkers::execute,this,std::placeholders::_1))
        .addRequirements(core::TaskRequirement_Connected::create({&d_image_in,&d_image_out, &d_real_markers, &d_tracker_markers}))
        .addInputs(core::TaskInput_OnAnyEvent::create({&d_scheduler}))
        .addInputs(core::TaskInput_OnTaskValidation::create())
        ;
    }

    void execute(core::TaskEvent *){
        OpenCVImageData image_out = d_image_out.beginEdit();
        cv::Mat mat_in = d_image_in.getValue().asCVMat();
        cv::Mat copy_mat;
        mat_in.copyTo(copy_mat);
        std::vector<Vec2i> real_markers = d_real_markers.getValue();
        std::vector<Vec2i> tracker_markers = d_tracker_markers.getValue();


        for (size_t i = 0;i<real_markers.size();i++) {
            auto point = real_markers[i];
            drawStar(copy_mat, cv::Point(point[0], point[1]), 20, cv::Scalar(0, 0, 255),i);
        }
        for (size_t i = 0;i<tracker_markers.size();i++) {
            auto point = tracker_markers[i];
            drawStar(copy_mat, cv::Point(point[0], point[1]), 20, cv::Scalar(255, 0, 0),i);
        }
        image_out.asCVMat() = copy_mat;
        d_image_out.setValue(image_out);
        d_image_out.endEdit();
    }
};
}

