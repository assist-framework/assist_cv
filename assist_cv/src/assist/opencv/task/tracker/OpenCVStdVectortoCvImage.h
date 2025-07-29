#pragma once

#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/model/Base.h>
#include <assist/core/model/TaskPolicy.h>
#include <opencv2/calib3d.hpp>
#include <chrono>


#include <assist/core/model/nodes/TaskNode.h>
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

namespace assist::opencv::Tools {


class OpenCVStdVectortoCvImage : public core::TaskNode {
public:

    DataLinkIn<std::vector<double>> d_vector_in;
    Params<bool> d_transposition;
    Params<bool> d_normalization;
    Params<Vec2u> d_resolution;
    Params<Vec2u> d_size;
    DataLinkOut<OpenCVImageData> d_image_out;

    LocalTask m_localTask;

    bool changeresolution = false;

    /*!
     * \fn OpenCVStdVectortoCvImage()
     * \brief Basic constructor
     *
     */
    OpenCVStdVectortoCvImage()
    : d_vector_in(_init("Std::Vector Input", "Image input"))
    , d_transposition(_init(true,"Transpose", "Transpose the output image"))
    , d_normalization(_init(false,"Normalization", "Normalize the output image"))
    , d_resolution(_init(Vec2u(2048,2048), "Resolution", "Set to change resolution"))
    , d_size(_init(Vec2u(2048,2048), "Size", "Size of the std::vector/input image"))
    , d_image_out(_init("imageOut", "Image output"))
    , m_localTask(_init(&OpenCVStdVectortoCvImage::execute,"execute","Execute OpenCVStdVectortoCvImage"))
    {

        m_localTask.addRequirements(core::TaskRequirement_Connected::create({&d_image_out,&d_vector_in}))
                   .addInputs(core::TaskInput_OnModification::create({&d_vector_in}))
                   .addInputs(core::TaskInput_OnTaskValidation::create())
                   .addInputs(core::TaskInput_OnParamModification::create({&d_resolution,&d_size,&d_transposition,&d_normalization}));

        d_resolution.signal_modification.add_callback([this](core::TaskEvent_Modification*){changeresolution = true;});
    }

    void execute(core::TaskEvent *){
        Vec2u resolution = d_resolution.getValue();
        std::vector vec = d_vector_in.getValue();
        Vec2u sizeofimage = d_size.getValue();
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
        OpenCVImageData & image_out = d_image_out.beginEdit();
        image_out.asCVMat() = image_mat;
        d_image_out.endEdit();
    }


};
}

