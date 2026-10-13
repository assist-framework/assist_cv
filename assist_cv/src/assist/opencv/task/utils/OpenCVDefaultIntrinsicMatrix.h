#pragma once

#include <assist/opencv/data/OpenCVImageData.h>
#include <assist/core/model/nodes/TaskNode.h>

namespace assist::opencv::utils {

class OpenCVDefaultIntrinsicMatrix : public core::TaskNode {
public:
    static const char* getDescription() {
        return "Generate approximate camera intrinsic parameters from an image size or resolution.";
    }


    /*!
     * \class OpenCVDefaultIntrinsicMatrix
     * \brief class to give the basic intrasec matrix from an OpenCVImage or the resolution, do not use both at the same time
     */

    // ==============================
    // Task: from resolution
    // ==============================
    class SetFromResolutionTask : public core::LocalTask
                                , public core::TaskRequirement_Connected
                                , public core::TaskInput_OnModification {
    public:
        DataLinkIn<Vec2u>& d_resolution;
        DataOut<assist::image::IntrinsicMatrixData>& d_intrinsicMatrix;

        SetFromResolutionTask(core::InitTask<OpenCVDefaultIntrinsicMatrix> const& init)
        : core::LocalTask(init)
        , core::TaskRequirement_Connected(&init.owner->d_resolution)
        , core::TaskInput_OnModification(&init.owner->d_resolution)
        , d_resolution(init.owner->d_resolution)
        , d_intrinsicMatrix(init.owner->d_intrinsicMatrix)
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
                           , public core::TaskRequirement_Connected
                           , public core::TaskInput_OnModification {
    public:
        DataLinkIn<OpenCVImageData>& d_image_in;
        DataOut<assist::image::IntrinsicMatrixData>& d_intrinsicMatrix;

        SetFromImageTask(core::InitTask<OpenCVDefaultIntrinsicMatrix> const& init)
        : LocalTask(init)
        , core::TaskRequirement_Connected(&init.owner->d_image_in)
        , core::TaskInput_OnModification(&init.owner->d_image_in)
        , d_image_in(init.owner->d_image_in)
        , d_intrinsicMatrix(init.owner->d_intrinsicMatrix)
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

    DataLinkIn<Vec2u> d_resolution;
    DataLinkIn<OpenCVImageData> d_image_in;
    DataOut<assist::image::IntrinsicMatrixData> d_intrinsicMatrix;
    SetFromResolutionTask t_resolution;
    SetFromImageTask t_image;

    OpenCVDefaultIntrinsicMatrix()
    : d_resolution(_init("Resolution Point","Input image width and height in pixels"))
    , d_image_in(_init("Image In","Input OpenCV image used to infer resolution"))
    , d_intrinsicMatrix(_init("imageIn", "Estimated camera intrinsic matrix (historical output pin name)"))
    , t_resolution(_init("setFromResolution","Update intrinsics using the resolution input"))
    , t_image(_init("setFromImage","Update intrinsics using the image input"))
    {}

};

}
