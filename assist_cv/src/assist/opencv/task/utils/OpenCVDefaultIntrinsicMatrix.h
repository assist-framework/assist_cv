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

    // ==============================
    // Task: from resolution
    // ==============================
    class SetFromResolutionTask : public core::LocalTask
                                , public core::TaskPolicy<core::TaskRequirement_Connected,core::TaskInput_OnModification> {
    public:
        DataLinkIn<Vec2u>& d_resolution;
        DataOut<assist::image::IntrinsicMatrixData>& d_intrinsicMatrix;

        SetFromResolutionTask(OpenCVDefaultIntrinsicMatrix * owner)
        : core::TaskRequirement_Connected(&owner->d_resolution)
        , core::TaskInput_OnModification(&owner->d_resolution)
        , d_resolution(owner->d_resolution)
        , d_intrinsicMatrix(owner->d_intrinsicMatrix)
        {}

        void on_modification(core::TaskEvent_Modification*) override {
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
    };

    // ==============================
    // Task: from image
    // ==============================
    class SetFromImageTask : public core::LocalTask
                           , public core::TaskPolicy<core::TaskRequirement_Connected,core::TaskInput_OnModification> {
    public:
        DataLinkIn<OpenCVImageData>& d_image_in;
        DataOut<assist::image::IntrinsicMatrixData>& d_intrinsicMatrix;

        SetFromImageTask(OpenCVDefaultIntrinsicMatrix * owner)
        : core::TaskRequirement_Connected(&owner->d_image_in)
        , core::TaskInput_OnModification(&owner->d_image_in)
        , d_image_in(owner->d_image_in)
        , d_intrinsicMatrix(owner->d_intrinsicMatrix)
        {}

        void on_modification(core::TaskEvent_Modification*) override {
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

    OpenCVDefaultIntrinsicMatrix()
    : d_resolution(_init("Resolution Point","Resolution"))
    , d_image_in(_init("Image In","Image In"))
    , d_intrinsicMatrix(_init("imageIn", "Image input"))
    {
        installTask<SetFromResolutionTask>("setFromResolution","set Intrinsics Matrix with Resolution",this);
        installTask<SetFromImageTask>("setFromImage","set Intrinsics Matrix with Image",this);
    }

};

}
