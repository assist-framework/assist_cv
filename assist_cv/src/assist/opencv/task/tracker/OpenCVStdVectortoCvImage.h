#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/core/model/tasks/TaskRequirements.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/type/Mat.h>
#include <assist/core/type/Vec.h>
#include <assist/opencv/data/OpenCVImageData.h>
#include <assist/opencv/task/BaseOpenCVFilter.h>
#include <assist/core/ObjectFactory.h>

#include <opencv2/calib3d.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>

#include <chrono>
#include <vector>
#include <iostream>
#include <cstring>

namespace assist::opencv::Tools {

class OpenCVStdVectortoCvImage : public core::SimpleTaskNode
                               , public core::TaskRequirement_Connected
                               , public core::TaskInput_OnModification
                               , public core::TaskInput_OnTaskValidation {
public:
    static const char* getDescription() {
        return "Convert a vector of pixel values into an OpenCV image, with optional normalization, transposition and resizing.";
    }

    core::DataLinkIn<std::vector<double>> d_vector_in;
    core::Params<bool> d_transposition;
    core::Params<bool> d_normalization;
    core::Params<Vec2u> d_resolution;
    core::Params<Vec2u> d_size;
    core::DataLinkOut<OpenCVImageData> d_image_out;
    bool changeresolution = false;

    /*!
 * \fn OpenCVStdVectortoCvImage()
 * \brief Basic constructor
 *
 */
    OpenCVStdVectortoCvImage()
        : d_vector_in(_init("Std::Vector Input", "Input std::vector<double> representing image pixels (row-major)"))
        , d_transposition(_init(true, "Transpose", "Transpose the output image"))
        , d_normalization(_init(false, "Normalization", "Normalize values to 0-255 for output"))
        , d_resolution(_init(Vec2u(2048,2048), "Resolution", "Target resolution; used to resize output"))
        , d_size(_init(Vec2u(2048,2048), "Size", "Original size of the input vector as Vec2u: [rows,cols]"))
        , d_image_out(_init("imageOut", "Converted OpenCV image containing values from the input vector"))
    {
        addRequirementsConnected({&d_image_out,&d_vector_in});
        addInputModification({&d_vector_in,&d_resolution,&d_size,&d_transposition,&d_normalization});
        // bind scheduler/name not required for modification inputs

        d_resolution.add_callback([this](){ changeresolution = true; });
    }

    //-----------------------------------------------------------------
    // Executed when vector or parameters are modified
    //-----------------------------------------------------------------
    void on_modification(core::TaskEvent_Modification *) override {
        execute();
    }

    //-----------------------------------------------------------------
    // Executed on task validation (same behaviour)
    //-----------------------------------------------------------------
    void on_validation(core::TaskEvent_TaskValidation *) override {
        execute();
    }

    //-----------------------------------------------------------------
    // Core processing (kept as in original)
    //-----------------------------------------------------------------
    void execute() {
        Vec2u resolution = d_resolution.getValue();
        std::vector<double> vec = d_vector_in.getValue();
        Vec2u sizeofimage = d_size.getValue();
        cv::Mat image_mat((int)sizeofimage[0], (int)sizeofimage[1], CV_64FC1);
        if (!vec.empty()) {
            std::memcpy(image_mat.data, vec.data(), vec.size() * sizeof(double));
        }
        if ((resolution[0] != sizeofimage[0]) || (resolution[1] != sizeofimage[1])) {
            cv::resize(image_mat, image_mat, cv::Size((int)resolution[1], (int)resolution[0]));
            if (changeresolution) {
                std::cout << "New resolution : " << image_mat.size() << std::endl;
                changeresolution = false;
            }
        }
        if (d_transposition.getValue()) {
            cv::transpose(image_mat, image_mat);
        }
        if (d_normalization.getValue()) {
            cv::normalize(image_mat, image_mat, 0, 255, cv::NORM_MINMAX, CV_8UC1);
        }
        OpenCVImageData & image_out = d_image_out.beginEdit();
        image_out.asCVMat() = image_mat;
        d_image_out.endEdit();
    }

private:
    // internal members (kept even if not externally referenced)
};

} // namespace assist::opencv::Tools
