#pragma once

#include <assist/core/type/Mat.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/model/TaskNode.h>
#include <assist/core/type/Vec.h>
#include <assist/opencv/data/OpenCVImageData.h>
#include <assist/core/model/TaskPolicy.h>

namespace assist::opencv::TestCalibration {



class TestCalibration : public core::TaskNode {
public:

    core::DataLinkIn<Vec3d> d_markers3d;
    core::DataLinkIn<image::ExtrinsicMatrixData> d_extrinsicMatrix;
    core::DataLinkIn<image::IntrinsicMatrixData> d_intrinsicMatrix;
    core::DataLinkIn<OpenCVImageData> d_imageIn;

    core::Params<bool> d_draw;

    TestCalibration()
    : d_markers3d(initLink(&d_markers3d, "markers3D", "3D points coordinates"))
    , d_extrinsicMatrix(initLink(&d_extrinsicMatrix, "extrinsicMatrix", "extrinsicMatrix"))
    , d_intrinsicMatrix(initLink(&d_intrinsicMatrix, "intrinsicMatrix", "intrinsicMatrix"))
    , d_imageIn(initLink(&d_imageIn,"imageIn","imageIn"))
    , d_draw(initParams(&d_draw,false,"drawCircle", "drawCircle"))
    {

        installTask(std::bind(&TestCalibration::execute,this))
                .addRequirements<core::TaskRequirement_Connected>({&d_markers3d,&d_extrinsicMatrix,&d_imageIn,&d_intrinsicMatrix})
                .addInputs<core::TaskInput_OnEvent<core::TaskEvent_Modification> >({&d_markers3d,&d_extrinsicMatrix,&d_intrinsicMatrix})
                .addInputs<core::TaskInput_OnTaskValidation >();

        d_draw.addCallback(std::bind(&TestCalibration::execute,this));
    }

    void execute() {
        image::ProjectionMatrixData proj(d_intrinsicMatrix.getValue(),d_extrinsicMatrix.getValue());
        Vec2d pos = proj.get2DFrom3DPosition(d_markers3d.getValue());
        cv::Point p;
        p.x = pos.x();
        p.y = pos.y();
        if(d_draw.getValue())
            cv::circle(d_imageIn.getValue().asCVMat(), p, 30, cv::Scalar(255,0,0));
    }

    };


}
