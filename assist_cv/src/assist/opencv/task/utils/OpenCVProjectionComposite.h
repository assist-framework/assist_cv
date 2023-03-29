#pragma once

#include <assist/opencv/task/BaseOpenCVTracker.h>

#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>
#include <assist/opencv/data/OpenCVImageData.h>
#include <assist/core/type/RangeData.h>
#include <assist/core/ObjectFactory.h>
#include <assist/core/model/TaskNode.h>

namespace assist::opencv {

class OpenCVProjectionComposite : public core::TaskNode {
public:

	core::DataLinkIn <IntrinsicMatrixData>   d_intrinsicMatrix;
	core::DataLinkIn <ExtrinsicMatrixData>   d_extrinsicMatrix;
	core::DataLinkOut <ProjectionMatrixData> d_projectionMatrix;

    OpenCVProjectionComposite()
    : d_intrinsicMatrix(initLink(&d_intrinsicMatrix,"intrinsicMatrix", "Position of the camera"))
    , d_extrinsicMatrix(initLink(&d_extrinsicMatrix,"extrinsicMatrix", "Projection matrix"))
    , d_projectionMatrix(initLink(&d_projectionMatrix,"projectionMatrix", "Model view matrix (2D/3D projection)")) {
        d_intrinsicMatrix.addOption(core::LinkOption::REQUIRED);
        d_extrinsicMatrix.addOption(core::LinkOption::REQUIRED);
        d_projectionMatrix.addOption(core::LinkOption::REQUIRED);

    }

	void execute() override
	{
        ProjectionMatrixData P(d_intrinsicMatrix.getValue(), d_extrinsicMatrix.getValue());
        d_projectionMatrix->setValue(P);
    }

};

}
