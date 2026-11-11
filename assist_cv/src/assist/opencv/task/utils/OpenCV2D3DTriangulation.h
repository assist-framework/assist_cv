#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/core/model/tasks/TaskRequirements.h>
#include <assist/core/type/Vec.h>
#include <assist/opencv/data/OpenCVImageData.h>
#include <assist/core/type/Mat.h>
#include <assist/core/ObjectFactory.h>

#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>
#include <vector>
#include <iostream>

namespace assist::opencv::utils {

/*!
 * \class OpenCV2D3DTriangulation
 * \brief Converts 2D positions from two cameras into 3D points using triangulation
 */
class OpenCV2D3DTriangulation : public core::SimpleTaskNode
                              , public core::TaskRequirement_Connected
                              , public core::TaskInput_OnModification {
public:
    static const char* getDescription() {
        return "Triangulate matching 2D image points from two calibrated camera views into 3D positions.";
    }

    core::DataLinkIn<std::vector<Vec2d>> d_cam1_points;
    core::DataLinkIn<std::vector<Vec2d>> d_cam2_points;
    core::DataLinkIn<assist::image::ProjectionMatrixData> d_projectionMatrix1;
    core::DataLinkIn<assist::image::ProjectionMatrixData> d_projectionMatrix2;
    core::DataLinkOut<std::vector<Vector3>> d_output;

    OpenCV2D3DTriangulation()
        : d_cam1_points(_init("cam1_points", "2D image points measured in camera 1 (pixels)"))
        , d_cam2_points(_init("cam2_points", "Corresponding 2D image points measured in camera 2 (pixels)"))
        , d_projectionMatrix1(_init("projectionMatrix1", "Projection matrix of camera 1"))
        , d_projectionMatrix2(_init("projectionMatrix2", "Projection matrix of camera 2"))
        , d_output(_init("output", "Output 3D positions"))
    {
        addRequirementsConnected({&d_cam1_points, &d_cam2_points, &d_projectionMatrix1, &d_projectionMatrix2, &d_output});
        addInputModification({&d_cam1_points, &d_cam2_points, &d_projectionMatrix1, &d_projectionMatrix2});
    }

protected:
    //-----------------------------------------------------------------
    // Executed when inputs are modified
    //-----------------------------------------------------------------
    void on_modification(core::TaskEvent_Modification *) override {
        const std::vector<Vec2d>& cam1_pts = d_cam1_points.getValue();
        const std::vector<Vec2d>& cam2_pts = d_cam2_points.getValue();

        if (cam1_pts.empty() || cam2_pts.empty()) return;
        if (cam1_pts.size() != cam2_pts.size()) {
            std::cout << "Cannot triangulate with different number of 2D points" << std::endl;
            return;
        }

        auto cam1_points = sofa2cv_points2f(cam1_pts);
        auto cam2_points = sofa2cv_points2f(cam2_pts);
        auto projection_matrix1 = sofa2cv(d_projectionMatrix1.getValue().getMatrix());
        auto projection_matrix2 = sofa2cv(d_projectionMatrix2.getValue().getMatrix());

        cv::Mat points_4d;
        cv::triangulatePoints(projection_matrix1, projection_matrix2, cam1_points, cam2_points, points_4d);

        std::vector<Vector3>& output = d_output.beginEdit();
        output.clear();
        for (int i = 0; i < points_4d.cols; i++) {
            auto point4d = points_4d.col(i);
            output.push_back(Vector3(point4d.at<float>(0), point4d.at<float>(1), point4d.at<float>(2)) / point4d.at<float>(3));
        }
        d_output.endEdit();
    }
};

// Native stereo reconstruction from two genuine experimental image frames.
// Correspondences are measured with SIFT, the fundamental matrix is robustly
// estimated, and the recovered relative pose is used for 3D triangulation.
// Without the original stereo scale, the reconstructed coordinates are up to
// an unknown metric scale: they must not be interpreted as patient-space data.
class OpenCVStereoFeatureTriangulation final : public core::SimpleTaskNode,
                                               public core::TaskRequirement_Connected,
                                               public core::TaskInput_OnModification,
                                               public core::TaskInput_OnTaskValidation {
public:
    core::DataLinkIn<OpenCVImageData> d_image1;
    core::DataLinkIn<OpenCVImageData> d_image2;
    core::Params<Vec4d> p_intrinsic1; // fx fy cx cy
    core::Params<Vec4d> p_intrinsic2; // fx fy cx cy
    core::DataOut<std::vector<Vec2d>> d_points1;
    core::DataOut<std::vector<Vec2d>> d_points2;
    core::DataOut<std::vector<Vec3d>> d_points3D;
    core::DataOut<std::vector<double>> d_fundamentalMatrix; // 3x3 row-major

    OpenCVStereoFeatureTriangulation();
    ~OpenCVStereoFeatureTriangulation() override;
    void on_modification(core::TaskEvent_Modification*) override { execute(); }
    void on_validation(core::TaskEvent_TaskValidation*) override { execute(); }
    void execute();
    static const char* getDescription() {
        return "SIFT stereo correspondences, RANSAC fundamental/essential geometry and calibrated relative-pose 3D triangulation";
    }
};

} // namespace assist::opencv::utils
