#pragma once

#include <ros2/opencvplugin/task/BaseOpenCVTracker.h>

#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>
#include <ros2/opencvplugin/data/OpenCVImageData.h>
#include <ros2/flow/type/RangeData.h>
#include <ros2/flow/ObjectFactory.h>
#include <ros2/flow/model/TaskNode.h>

namespace ros2::opencvplugin::utils {

class OpenCVProjectionComposite : public flow::TaskNode {
public:

	flow::DataLinkIn <IntrinsicMatrixData>   d_intrinsicMatrix;
	flow::DataLinkIn <ExtrinsicMatrixData>   d_extrinsicMatrix;
	flow::DataLinkOut <ProjectionMatrixData> d_projectionMatrix;

    OpenCVProjectionComposite()
    : d_intrinsicMatrix(initLink(&d_intrinsicMatrix,"intrinsicMatrix", "Position of the camera"))
    , d_extrinsicMatrix(initLink(&d_extrinsicMatrix,"extrinsicMatrix", "Projection matrix"))
    , d_projectionMatrix(initLink(&d_projectionMatrix,"projectionMatrix", "Model view matrix (2D/3D projection)")) {
        d_intrinsicMatrix.addOption(flow::LinkOption::REQUIRED);
        d_extrinsicMatrix.addOption(flow::LinkOption::REQUIRED);
        d_projectionMatrix.addOption(flow::LinkOption::REQUIRED);

    }

	void execute() override
	{
        ProjectionMatrixData P(d_intrinsicMatrix.getValue(), d_extrinsicMatrix.getValue());
        d_projectionMatrix->setValue(P);
    }

};

}
