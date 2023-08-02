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
    core::DataLinkIn<image::ProjectionMatrixData> d_projectionMatrix;
    core::DataLinkIn<OpenCVImageData> d_imageIn;

    core::Params<bool> d_draw;

    TestCalibration()
    : d_markers3d(initLink(&d_markers3d, "markers3D", "3D points coordinates"))
    , d_projectionMatrix(initLink(&d_projectionMatrix, "projectionMatrix", "projectionMatrix"))
    , d_imageIn(initLink(&d_imageIn,"imageIn","imageIn"))
    , d_draw(initParams(&d_draw,false,"drawCircle", "drawCircle"))
    {

        installTask("execute", std::bind(&TestCalibration::execute,this,std::placeholders::_1))
                .addRequirements<core::TaskRequirement_Connected>({&d_markers3d,&d_projectionMatrix,&d_imageIn,})
                .addInputs<core::TaskInput_OnEvent<core::TaskEvent_Modification> >({&d_markers3d,&d_projectionMatrix,})
                .addInputs<core::TaskInput_OnTaskValidation >();

        d_draw.addCallback([this]() {
            core::TaskEvent::SPtr ev = core::TaskEvent::create<core::TaskEvent>();
            execute(ev.get());
        });
    }

    void execute(core::TaskEvent *) {
        if (d_markers3d.isConnected() && d_projectionMatrix.isConnected()){
                Vec2d pos = d_projectionMatrix.getValue().get2DFrom3DPosition(d_markers3d.getValue());
                cv::Point p;
                p.x = pos.x();
                p.y = pos.y();
                if (d_draw.getValue())
                    cv::circle(d_imageIn.getValue().asCVMat(), p, 30, cv::Scalar(255,0,0));
        }
    }

    };


}
