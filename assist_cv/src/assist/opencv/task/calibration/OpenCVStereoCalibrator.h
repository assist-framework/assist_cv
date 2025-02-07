#pragma once

#include <assist/core/type/RigidTypes.h>
#include <assist/opencv/data/BaseOpenCVData.h>
#include <assist/core/type/Mat.h>
#include <assist/core/model/nodes/TaskNode.h>

#include <Eigen/Eigen>
#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>

#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/model/TaskPolicy.h>

namespace assist::opencv::calibration {

class OpenCVStereoCalibrator : public core::TaskNode {
public:

    DataLinkIn<std::vector<Vector3>> d_obj_points;
    DataLinkIn<std::vector<Vector2>> d_cam1_points;
    DataLinkIn<std::vector<Vector2>> d_cam2_points;
    DataLinkIn<assist::image::ProjectionMatrixData> d_cam1_intrinsicMatrix;
    DataLinkIn<assist::image::ProjectionMatrixData> d_cam2_intrinsicMatrix;
    DataLinkIn<std::vector<double>> d_cam1_distortionCoefficients;
    DataLinkIn<std::vector<double>> d_cam2_distortionCoefficients;
    DataLinkIn<Vec2u> d_resolution;

    DataLinkOut<Rigid> d_T_12;
    DataLinkOut<Matrix3> d_fundamentalMatrix;
    DataLinkOut<Matrix3> d_essentialMatrix;

    OpenCVStereoCalibrator()
        : d_obj_points(initLink(&d_obj_points, "obj_points", "3d positions in the object's coordinate"))
        , d_cam1_points(initLink(&d_cam1_points, "cam1_points", "list of 2D points from camera 1"))
        , d_cam2_points(initLink(&d_cam2_points, "cam2_points", "list of 2D points from camera 2"))
        , d_cam1_intrinsicMatrix(initLink(&d_cam1_intrinsicMatrix, "cam1_intrinsicMatrix", "camera matrix calibration"))
        , d_cam2_intrinsicMatrix(initLink(&d_cam2_intrinsicMatrix, "cam2_intrinsicMatrix", "camera matrix calibration"))
        , d_cam1_distortionCoefficients(initLink(&d_cam1_distortionCoefficients, "cam1_distortionCoefficients", "distortion coefficients"))
        , d_cam2_distortionCoefficients(initLink(&d_cam2_distortionCoefficients, "cam2_distortionCoefficients", "distortion coefficients"))
        , d_resolution(initLink(&d_resolution, "resolution", "Image size"))
        , d_T_12(initLink(&d_T_12, "T_12", "Pose transformation camera 1 -> 2"))
        , d_fundamentalMatrix(initLink(&d_fundamentalMatrix, "fundamentalMatrix", "Fundamental matrix transformation 1 -> 2"))
        , d_essentialMatrix(initLink(&d_essentialMatrix, "essentialMatrix", "Fundamental matrix transformation 1 -> 2"))
    {

        installTask("calibrate",std::bind(&OpenCVStereoCalibrator::calibrate,this,std::placeholders::_1))
                .addRequirements(core::TaskRequirement_Connected::create({&d_cam1_points,&d_cam2_points,&d_obj_points,&d_cam1_intrinsicMatrix,&d_cam2_intrinsicMatrix,&d_cam1_distortionCoefficients,&d_cam2_distortionCoefficients,&d_resolution}))
                .addInputs(core::TaskInput_OnModification::create({&d_cam1_points,&d_cam2_points,&d_obj_points,&d_cam1_intrinsicMatrix,&d_cam2_intrinsicMatrix,&d_cam1_distortionCoefficients,&d_cam2_distortionCoefficients,&d_resolution}))
                ;
    }

    void calibrate(core::TaskEvent *)
    {
        const std::vector<Vector2>& cam1_pts = d_cam1_points.getValue();
        const std::vector<Vector2>& cam2_pts = d_cam2_points.getValue();

        if (cam1_pts.empty() || cam2_pts.empty()) return;

        if (cam1_pts.size() != cam2_pts.size() || cam2_pts.size() < 8)
        {
            std::cout << ("OpenCVStereoCalibrator: ") << "Cannot calibrate with different size of 2D/3D points" << std::endl;
            return;
        }
        std::vector<std::vector<cv::Point3f>> obj_points;
        std::vector<std::vector<cv::Point2f>> cam1_points, cam2_points;
        obj_points.push_back(sofa2cv_points3f(d_obj_points.getValue()));
        cam1_points.push_back(sofa2cv_points2f(d_cam1_points.getValue()));
        cam2_points.push_back(sofa2cv_points2f(d_cam2_points.getValue()));

        cv::Mat K1 = sofa2cv(d_cam1_intrinsicMatrix.getValue().getMatrix());
        cv::Mat K2 = sofa2cv(d_cam2_intrinsicMatrix.getValue().getMatrix());
        cv::Mat D1 = sofa2cv(d_cam1_distortionCoefficients.getValue());
        cv::Mat D2 = sofa2cv(d_cam2_distortionCoefficients.getValue());
        cv::Size size = cv::Size(d_resolution.getValue()[0], d_resolution.getValue()[0]);
        cv::Mat R, T, E, F, errors;

        cv::stereoCalibrate(obj_points, cam1_points, cam2_points, K1, D1, K2, D2, size, R, T, E, F, errors);
        PoseData T_PoseData(R, T);
        d_T_12.setValue(T_PoseData.getRigidPose());
        Matrix3 essentialMat;
        cv2sofa<3, 3>(E, essentialMat);
        d_essentialMatrix.setValue(essentialMat);
        Matrix3 fundamentalMat;
        cv2sofa<3, 3>(F, fundamentalMat);
        d_fundamentalMatrix.setValue(fundamentalMat);
    }

};

}
