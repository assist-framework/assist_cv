#pragma once

#include <assist/core/type/RigidTypes.h>
#include <assist/opencv/data/BaseOpenCVData.h>
#include <assist/core/type/Mat.h>
#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/core/model/tasks/TaskRequirements.h>
#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>
#include <vector>

namespace assist::opencv::calibration {

class OpenCVStereoCalibrator : public core::SimpleTaskNode
                             , public core::TaskRequirement_Connected
                             , public core::TaskInput_OnModification {
public:
    static const char* getDescription() {
        return "Estimate relative stereo camera pose, essential and fundamental matrices from matched calibration points.";
    }

    DataLinkIn<std::vector<Vector3>> d_obj_points;
    DataLinkIn<std::vector<Vec2d>> d_cam1_points;
    DataLinkIn<std::vector<Vec2d>> d_cam2_points;
    DataLinkIn<assist::image::ProjectionMatrixData> d_cam1_intrinsicMatrix;
    DataLinkIn<assist::image::ProjectionMatrixData> d_cam2_intrinsicMatrix;
    DataLinkIn<std::vector<double>> d_cam1_distortionCoefficients;
    DataLinkIn<std::vector<double>> d_cam2_distortionCoefficients;
    DataLinkIn<Vec2u> d_resolution;

    DataLinkOut<Rigid> d_T_12;
    DataLinkOut<Matrix3> d_fundamentalMatrix;
    DataLinkOut<Matrix3> d_essentialMatrix;

    OpenCVStereoCalibrator()
        : d_obj_points(_init("obj_points", "3D positions in object coordinates"))
        , d_cam1_points(_init("cam1_points", "List of 2D points from camera 1"))
        , d_cam2_points(_init("cam2_points", "List of 2D points from camera 2"))
        , d_cam1_intrinsicMatrix(_init("cam1_intrinsicMatrix", "Camera 1 intrinsic matrix"))
        , d_cam2_intrinsicMatrix(_init("cam2_intrinsicMatrix", "Camera 2 intrinsic matrix"))
        , d_cam1_distortionCoefficients(_init("cam1_distortionCoefficients", "Camera 1 distortion coefficients"))
        , d_cam2_distortionCoefficients(_init("cam2_distortionCoefficients", "Camera 2 distortion coefficients"))
        , d_resolution(_init("resolution", "Camera image resolution in pixels (width, height)"))
        , d_T_12(_init("T_12", "Pose transformation camera 1 -> 2"))
        , d_fundamentalMatrix(_init("fundamentalMatrix", "Fundamental matrix camera 1 -> 2"))
        , d_essentialMatrix(_init("essentialMatrix", "Essential matrix camera 1 -> 2"))
    {
        addRequirementsConnected({&d_cam1_points, &d_cam2_points, &d_obj_points, &d_cam1_intrinsicMatrix, &d_cam2_intrinsicMatrix, &d_cam1_distortionCoefficients, &d_cam2_distortionCoefficients, &d_resolution});
    }

protected:
    //-----------------------------------------------------------------
    // Called when any input modification occurs
    //-----------------------------------------------------------------
    void on_modification(core::TaskEvent_Modification *) override
    {
        const auto& cam1_pts = d_cam1_points.getValue();
        const auto& cam2_pts = d_cam2_points.getValue();

        if (cam1_pts.empty() || cam2_pts.empty())
            return;

        if (cam1_pts.size() != cam2_pts.size() || cam2_pts.size() < 8) {
            std::cout << "OpenCVStereoCalibrator: Cannot calibrate with different size of 2D/3D points" << std::endl;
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
        cv::Size size(d_resolution.getValue()[0], d_resolution.getValue()[1]);
        cv::Mat R, T, E, F, errors;

        cv::stereoCalibrate(obj_points, cam1_points, cam2_points, K1, D1, K2, D2, size, R, T, E, F, errors);

        PoseData T_PoseData(R, T);
        d_T_12.setValue(T_PoseData.getRigidPose());

        Matrix3 essentialMat;
        cv2sofa<3,3>(E, essentialMat);
        d_essentialMatrix.setValue(essentialMat);

        Matrix3 fundamentalMat;
        cv2sofa<3,3>(F, fundamentalMat);
        d_fundamentalMatrix.setValue(fundamentalMat);
    }
};

} // namespace assist::opencv::calibration
