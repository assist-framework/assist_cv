//#pragma once

//#include "assist/core/model/TaskNode.h"
//#include <assist/core/type/RigidTypes.h>
//#include <assist/core/model/Base.h>
//#include <assist/core/model/TaskPolicy.h>
//#include <opencv2/calib3d.hpp>
//#include <chrono>


//#include "assist/core/model/TaskNode.h"
//#include <assist/core/type/RigidTypes.h>
//#include <assist/core/model/Base.h>
//#include <assist/core/model/TaskPolicy.h>
//#include <opencv2/calib3d.hpp>
//#include <assist/core/type/Mat.h>
//#include <assist/core/type/Vec.h>
//#include <assist/opencv/data/OpenCVImageData.h>

//#include <assist/opencv/task/BaseOpenCVFilter.h>
//#include <opencv2/highgui.hpp>
//#include <opencv2/opencv.hpp>
//#include <assist/core/ObjectFactory.h>
//#include <assist/core/components/RTScheduler.h>

//#include "assist/opencv/task/BaseOpenCVStreamer.h"
//#include <stdio.h>

//#include <atomic>
//#include <string>
//#include <thread>
//#include <mutex>

//#include "opencv2/opencv.hpp"

//namespace assist::opencv::LiverMarkerTracker {

//class OpenCVStdVectortoCvImage : public core::TaskNode {
//public:
//    core::DataLinkIn<std::vector<double>> d_vector_in;
//    core::DataLinkOut<OpenCVImageData> d_image_out;
//    core::Params<bool> d_transposition;
//    core::Params<Vec2i> d_resolution;
//    core::Params<Vec2i> d_size;
//    core::Params<bool> d_normalization;

//    bool changeresolution = false;

//    /*!
//     * \fn OpenCVStdVectortoCvImage()
//     * \brief Basic constructor
//     *
//     */
//    OpenCVStdVectortoCvImage()
//    : d_vector_in(initLink(&d_vector_in,"Std::Vector Input", "Image input"))
//    , d_transposition(initParams(&d_transposition,true,"Transpose", "Transpose the output image"))
//    , d_normalization(initParams(&d_normalization,false,"Normalization", "Normalize the output image"))
//    , d_resolution(initParams(&d_resolution, Vec2i(2048,2048), "Resolution", "Set to change resolution"))
//    , d_size( initParams(&d_size, Vec2i(2048,2048), "Size", "Size of the std::vector/input image"))
//    , d_image_out(initLink(&d_image_out,"imageOut", "Image output"))
//    {

//        installTask("execute",std::bind(&OpenCVStdVectortoCvImage::execute,this,std::placeholders::_1))
//                .addRequirements(core::TaskRequirement_Connected::create({&d_image_out,&d_vector_in}))
//                .addInputs(core::TaskInput_OnAnyEvent::create({&d_vector_in,&d_transposition,&d_normalization,&d_resolution}))
//                .addInputs(core::TaskInput_OnTaskValidation::create())
//                ;
//        installTask("resolution",std::bind(&OpenCVStdVectortoCvImage::resolution,this,std::placeholders::_1))
//                .addRequirements(core::TaskRequirement_Connected::create({&d_image_out,&d_vector_in}))
//                .addInputs(core::TaskInput_OnAnyEvent::create({&d_resolution}))
//                .addInputs(core::TaskInput_OnTaskValidation::create())
//                ;
//    }
//    void resolution(core::TaskEvent *){
//        changeresolution = true;
//    }

//    void execute(core::TaskEvent *){
//        OpenCVImageData image_out = d_image_out.beginEdit();
//        Vec2i resolution = d_resolution.getValue();
//        std::vector vec = d_vector_in.getValue();
//        Vec2i sizeofimage = d_size.getValue();
//        cv::Mat image_mat(sizeofimage[0],sizeofimage[1],CV_64FC1);
//        memcpy(image_mat.data, vec.data(), vec.size() * sizeof(double));
//        if((resolution[0] != sizeofimage[0]) or (resolution[1] != sizeofimage[1])){
//            cv::resize(image_mat,image_mat,cv::Size(resolution[0], resolution[1]));
//            if(changeresolution){
//                std::cout << "New resolution : " << image_mat.size() << std::endl;
//                changeresolution = false;
//            }
//        }
//        if(d_transposition.getValue())
//        {
//            cv::transpose(image_mat,image_mat);
//        }
//        if(d_normalization.getValue())
//        {
//            cv::normalize(image_mat, image_mat, 0, 255, cv::NORM_MINMAX, CV_8UC1);
//        }
//        image_out.asCVMat() = image_mat;
//        d_image_out.setValue(image_out);
//        d_image_out.endEdit();
//    }
//};
//}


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

#include "assist/opencv/task/BaseOpenCVStreamer.h"
#include <stdio.h>

#include <atomic>
#include <string>
#include <thread>
#include <mutex>

#include "opencv2/opencv.hpp"

namespace assist::opencv::LiverMarkerTracker {


class OpenCVStdVectortoCvImage : public core::TaskNode {
public:

    core::DataLinkIn<std::vector<double>> d_vector_in;
    core::DataLinkOut<OpenCVImageData> d_image_out;
    core::Params<bool> d_transposition;
    core::Params<Vec2i> d_resolution;
    core::Params<Vec2i> d_size;
    core::Params<bool> d_normalization;

    bool changeresolution = false;

    /*!
     * \fn OpenCVStdVectortoCvImage()
     * \brief Basic constructor
     *
     */
    OpenCVStdVectortoCvImage()
    : d_vector_in(initLink(&d_vector_in,"Std::Vector Input", "Image input"))
    , d_transposition(initParams(&d_transposition,true,"Transpose", "Transpose the output image"))
    , d_normalization(initParams(&d_normalization,false,"Normalization", "Normalize the output image"))
    , d_resolution(initParams(&d_resolution, Vec2i(2048,2048), "Resolution", "Set to change resolution"))
    , d_size( initParams(&d_size, Vec2i(2048,2048), "Size", "Size of the std::vector/input image"))
    , d_image_out(initLink(&d_image_out,"imageOut", "Image output"))
    {

        installTask("execute",std::bind(&OpenCVStdVectortoCvImage::execute,this,std::placeholders::_1))
                .addRequirements(core::TaskRequirement_Connected::create({&d_image_out,&d_vector_in}))
                .addInputs(core::TaskInput_OnModification::create({&d_vector_in,&d_transposition,&d_normalization,&d_resolution}))
                .addInputs(core::TaskInput_OnTaskValidation::create())
                ;
        installTask("resolution",std::bind(&OpenCVStdVectortoCvImage::resolution,this,std::placeholders::_1))
                .addRequirements(core::TaskRequirement_Connected::create({&d_image_out,&d_vector_in}))
                .addInputs(core::TaskInput_OnModification::create({&d_resolution}))
                .addInputs(core::TaskInput_OnTaskValidation::create())
                ;
    }

    void resolution(core::TaskEvent *){
        changeresolution = true;
    }

    void execute(core::TaskEvent *){
        Vec2i resolution = d_resolution.getValue();
        std::vector vec = d_vector_in.getValue();
        Vec2i sizeofimage = d_size.getValue();
        cv::Mat image_mat(sizeofimage[0],sizeofimage[1],CV_64FC1);
        memcpy(image_mat.data, vec.data(), vec.size() * sizeof(double));
        if((resolution[0] != sizeofimage[0]) or (resolution[1] != sizeofimage[1])){
            cv::resize(image_mat,image_mat,cv::Size(resolution[0], resolution[1]));
            if(changeresolution){
                std::cout << "New resolution : " << image_mat.size() << std::endl;
                changeresolution = false;
            }
        }
        if(d_transposition.getValue())
        {
            cv::transpose(image_mat,image_mat);
        }
        if(d_normalization.getValue())
        {
            cv::normalize(image_mat, image_mat, 0, 255, cv::NORM_MINMAX, CV_8UC1);
        }
        image_out.asCVMat() = image_mat;
        d_image_out.beginEdit();
        d_image_out.setValue(image_out);
        d_image_out.endEdit();
    }
private :
    OpenCVImageData image_out;
};
}

