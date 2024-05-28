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


class OpenCVStdVectortoCvImage : public core::TaskNode {
public:
    core::DataLinkIn<std::vector<double>> d_vector_in;
    core::DataLinkOut<OpenCVImageData> d_image_out;

    /*!
     * \fn OpenCVStdVectortoCvImage()
     * \brief Basic constructor
     *
     */
    OpenCVStdVectortoCvImage()
    : d_vector_in(initLink(&d_vector_in,"Std::Vector Input", "Image input"))
    , d_image_out(initLink(&d_image_out,"imageOut", "Image output"))
    {

        installTask("execute",std::bind(&OpenCVStdVectortoCvImage::execute,this,std::placeholders::_1))
                .addRequirements(core::TaskRequirement_Connected::create({&d_image_out,&d_vector_in}))
                .addInputs(core::TaskInput_OnAnyEvent::create({&d_vector_in}))
                .addInputs(core::TaskInput_OnTaskValidation::create())
                ;
    }

    void execute(core::TaskEvent *){
        OpenCVImageData image_out = d_image_out.beginEdit();
        std::vector vec = d_vector_in.getValue();
        cv::Mat image_mat(2048,2048,CV_64FC1);
        memcpy(image_mat.data, vec.data(), vec.size() * sizeof(double));
        cv::transpose(image_mat,image_mat);
        cv::normalize(image_mat, image_mat, 0, 255, cv::NORM_MINMAX, CV_8UC1);
        image_out.asCVMat() = image_mat;
        d_image_out.setValue(image_out);
        d_image_out.endEdit();
    }
};
}

