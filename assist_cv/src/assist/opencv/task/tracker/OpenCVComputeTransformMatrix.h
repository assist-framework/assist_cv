#pragma once

#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/core/type/Vec.h>
#include <assist/core/type/Mat.h>
#include <assist/opencv/data/OpenCVImageData.h>
#include <opencv2/opencv.hpp>
#include <vector>
#include <stdexcept>

namespace assist::opencv::LiverMarkerTracker {

class OpenCVComputeTransformMatrix : public core::SimpleTaskNode
                                   , public core::TaskRequirement_Connected
                                   , public core::TaskInput_OnModification
                                   , public core::TaskInput_OnTaskValidation {
public:
    static const char* getDescription() {
        return "Estimate a 3D transformation from corresponding old and new 3D marker positions.";
    }

    core::DataLinkIn<std::vector<Vec3d>> d_tracker_markers_3D_old;
    core::DataLinkIn<std::vector<Vec3d>> d_tracker_markers_3D_new;
    core::DataLinkOut<image::ProjectionMatrixData> d_transform;

    OpenCVComputeTransformMatrix()
        : d_tracker_markers_3D_old(_init("Old 3D positions", "Original 3D marker positions, paired with the new positions"))
        , d_tracker_markers_3D_new(_init("New 3D positions", "Updated 3D marker positions in corresponding order"))
        , d_transform(_init("Transform Matrix", "Output of the 3D transformation matrix"))
    {
        addRequirementsConnected({&d_tracker_markers_3D_new, &d_tracker_markers_3D_old, &d_transform});
        addInputModification({&d_tracker_markers_3D_new, &d_tracker_markers_3D_old});
    }

protected:
    //-----------------------------------------------------------------
    // Exécuté à chaque modification des inputs
    //-----------------------------------------------------------------
    void on_modification(core::TaskEvent_Modification *) override {
        image::ProjectionMatrixData &projection_matrix = d_transform.beginEdit();
        cv::Mat transform_matrix = computeTransformationMatrix(d_tracker_markers_3D_old.getValue(), d_tracker_markers_3D_new.getValue());

        Mat3x4d matrix;
        for (int r = 0; r < 3; ++r) {
            for (int c = 0; c < 4; ++c) {
                matrix(r, c) = transform_matrix.at<double>(r, c);
            }
        }

        projection_matrix = matrix;
        d_transform.endEdit();
    }

    //-----------------------------------------------------------------
    // Validation = même comportement que on_modification
    //-----------------------------------------------------------------
    void on_validation(core::TaskEvent_TaskValidation *) override {
        on_modification(nullptr);
    }

    //-----------------------------------------------------------------
    // Méthode utilitaire
    //-----------------------------------------------------------------
    cv::Mat computeTransformationMatrix(const std::vector<Vec3d> &srcPoints, const std::vector<Vec3d> &dstPoints) {
        if (srcPoints.size() != dstPoints.size() || srcPoints.size() < 4) {
            throw std::runtime_error("Both input point sets must have the same number of points and at least 4 points.");
        }

        cv::Mat srcMat(static_cast<int>(srcPoints.size()), 3, CV_64F, (void *)srcPoints.data());
        cv::Mat dstMat(static_cast<int>(dstPoints.size()), 3, CV_64F, (void *)dstPoints.data());

        cv::Mat outAffine;
        std::vector<uchar> inliers;

        int numInliers = cv::estimateAffine3D(srcMat, dstMat, outAffine, inliers);
        if (numInliers == 0) {
            throw std::runtime_error("Could not compute the affine transformation matrix.");
        }

        return outAffine;
    }
};

} // namespace assist::opencv::LiverMarkerTracker
