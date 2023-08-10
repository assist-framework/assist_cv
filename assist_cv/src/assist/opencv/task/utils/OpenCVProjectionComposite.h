#pragma once

#include <assist/opencv/task/BaseOpenCVTracker.h>

#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>
#include <assist/opencv/data/OpenCVImageData.h>
#include <assist/core/type/RangeData.h>
#include <assist/core/ObjectFactory.h>
#include <assist/core/model/TaskNode.h>
#include <assist/core/model/TaskPolicy.h>

namespace assist::opencv {

class OpenCVProjectionComposite : public core::TaskNode {
public:

	core::DataLinkIn <image::IntrinsicMatrixData>   d_intrinsicMatrix;
	core::DataLinkIn <image::ExtrinsicMatrixData>   d_extrinsicMatrix;
	core::DataLinkOut <image::ProjectionMatrixData> d_projectionMatrix;

    OpenCVProjectionComposite()
    : d_intrinsicMatrix(initLink(&d_intrinsicMatrix,"intrinsicMatrix", "Position of the camera"))
    , d_extrinsicMatrix(initLink(&d_extrinsicMatrix,"extrinsicMatrix", "Projection matrix"))
    , d_projectionMatrix(initLink(&d_projectionMatrix,"projectionMatrix", "Model view matrix (2D/3D projection)"))
    {

        installTask("execute", std::bind(&OpenCVProjectionComposite::execute,this,std::placeholders::_1))
        .addRequirements(core::TaskRequirement_Connected::create({&d_projectionMatrix,&d_intrinsicMatrix,&d_extrinsicMatrix}))
        .addInputs(core::TaskInput_OnModification::create({&d_intrinsicMatrix,&d_extrinsicMatrix}))
        .addInputs(core::TaskInput_OnTaskValidation::create())
        ;
    }

    void execute(core::TaskEvent *) {
		image::ProjectionMatrixData P(d_intrinsicMatrix.getValue(), d_extrinsicMatrix.getValue());
        d_projectionMatrix.setValue(P);
    }

};

}
