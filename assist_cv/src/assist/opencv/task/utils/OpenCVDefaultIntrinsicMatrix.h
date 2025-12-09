#pragma once

#include <assist/opencv/data/OpenCVImageData.h>

#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/model/tasks/TaskPolicy.h>

namespace assist::opencv::utils {

class OpenCVDefaultIntrinsicMatrix : public core::TaskNode {
public:

    /*!
     * \class OpenCVDefaultIntrinsicMatrix
     * \brief class to give the basic intrasec matrix from an OpenCVImage or the resolution, do not use both at the same time
     */

    DataLinkIn<Vec2u> d_resolution;
    DataLinkIn<OpenCVImageData> d_image_in;
    DataOut<assist::image::IntrinsicMatrixData> d_intrinsicMatrix;

    OpenCVDefaultIntrinsicMatrix()
        : d_resolution(_init("Resolution Point","Resolution"))
        , d_image_in(_init("Image In","Image In"))
        , d_intrinsicMatrix(_init("imageIn", "Image input"))
    {
        installTask("setFromResolution","set Intrinsics Matrix with Resolution")
        .addRequirement<core::TaskRequirement_Connected>(&d_resolution)
        .addInput<core::TaskInput_OnModification>(core::make_trampoline<&OpenCVDefaultIntrinsicMatrix::setIntrinsicsMatrixwithResolution>(),this,&d_resolution);

        installTask("setFromImage","set Intrinsics Matrix with Image")
        .addRequirement<core::TaskRequirement_Connected>(&d_image_in)
        .addInput<core::TaskInput_OnModification>(core::make_trampoline<&OpenCVDefaultIntrinsicMatrix::setIntrinsicsMatrixwithResolution>(),this,&d_image_in);
    }

    void setIntrinsicsMatrixwithResolution(core::TaskEvent_Modification *) {

        int w = d_resolution.getValue()[0];
        int h = d_resolution.getValue()[1];

        int max_d = std::max(w, h);

        double fx = max_d;
        double s  = 0.0;
        double x0 = w / 2.0;

        double fy = max_d;
        double y0 = h / 2.0;

        assist::image::IntrinsicMatrixData M(fx, s, x0, fy, y0);
        d_intrinsicMatrix.setValue(M);
    }

    void setIntrinsicsMatrixwithImage(core::TaskEvent_Modification *) {

        int w = d_image_in.getValue().width();
        int h = d_image_in.getValue().height();

        int max_d = std::max(w, h);

        double fx = max_d;
        double s  = 0.0;
        double x0 = w / 2.0;

        double fy = max_d;
        double y0 = h / 2.0;

        assist::image::IntrinsicMatrixData M(fx, s, x0, fy, y0);
        d_intrinsicMatrix.setValue(M);
    }

};

}
