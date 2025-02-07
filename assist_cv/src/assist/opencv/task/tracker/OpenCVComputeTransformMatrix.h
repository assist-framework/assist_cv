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

#include <Eigen/Dense>

namespace assist::opencv::LiverMarkerTracker {

class OpenCVComputeTransformMatrix : public core::TaskNode {
public:

    core::DataLinkIn<std::vector<Vec3d> > d_tracker_markers_3D_old;
    core::DataLinkIn<std::vector<Vec3d> > d_tracker_markers_3D_new;
    core::DataLinkOut<image::ProjectionMatrixData> d_transform;

    /*!
     * \fn OpenCVComputeTransformMatrix()
     * Compute transformMAtrix between two set of 3D points, minimum 4 3D points.
     * \brief Basic constructor
     *
     */
    OpenCVComputeTransformMatrix()
        : d_tracker_markers_3D_old(initLink(&d_tracker_markers_3D_old,"Old 3D positions", "First set of positions in 3D"))
        , d_tracker_markers_3D_new(initLink(&d_tracker_markers_3D_new,"New 3D positions", "Second set of positions in 3D"))
        , d_transform(initLink(&d_transform,"Transform Matrix", "Outpout of the transform matrix in classic format"))
    {
        installTask("execute",std::bind(&OpenCVComputeTransformMatrix::execute,this,std::placeholders::_1))
                .addRequirements(core::TaskRequirement_Connected::create({&d_tracker_markers_3D_new,&d_tracker_markers_3D_old,&d_transform}))
                .addInputs(core::TaskInput_OnModification::create({&d_tracker_markers_3D_new,&d_tracker_markers_3D_old}))
                .addInputs(core::TaskInput_OnTaskValidation::create())
                ;
    }



    void execute(core::TaskEvent *){
        cv::Mat transform_matrix =  computeTransformationMatrix(d_tracker_markers_3D_old.getValue(),d_tracker_markers_3D_new.getValue());
        image::ProjectionMatrixData &projection_matrix = d_transform.beginEdit();

        Mat3x4d matrix ;
        matrix(0,0) = transform_matrix.at<double>(0,0);
        matrix(0,1) = transform_matrix.at<double>(0,1);
        matrix(0,2) = transform_matrix.at<double>(0,2);
        matrix(0,3) = transform_matrix.at<double>(0,3);
        matrix(1,0) = transform_matrix.at<double>(1,0);
        matrix(1,1) = transform_matrix.at<double>(1,1);
        matrix(1,2) = transform_matrix.at<double>(1,2);
        matrix(1,3) = transform_matrix.at<double>(1,3);
        matrix(2,0) = transform_matrix.at<double>(2,0);
        matrix(2,1) = transform_matrix.at<double>(2,1);
        matrix(2,2) = transform_matrix.at<double>(2,2);
        matrix(2,3) = transform_matrix.at<double>(2,3);

        projection_matrix = matrix;

        d_transform.endEdit();
    }

    cv::Mat computeTransformationMatrix(const std::vector<Vec3d>& srcPoints, const std::vector<Vec3d>& dstPoints) {
        // Check if the number of points in both sets are equal
        if (srcPoints.size() != dstPoints.size() || srcPoints.size() < 4) {
            throw std::runtime_error("Both input point sets must have the same number of points and at least 4 points.");
        }

        cv::Mat srcMat(srcPoints.size(), 3, CV_64F, (void*)srcPoints.data());
        cv::Mat dstMat(dstPoints.size(), 3, CV_64F, (void*)dstPoints.data());

        cv::Mat outAffine;
        std::vector<uchar> inliers;

        int numInliers = cv::estimateAffine3D(srcMat, dstMat, outAffine, inliers);

        if (numInliers == 0) {
            throw std::runtime_error("Could not compute the affine transformation matrix.");
        }

        return outAffine;
    }


};
}

