#pragma once

#include <sofa/core/objectmodel/KeypressedEvent.h>
#include <sofa/type/RigidTypes.h>
//#include <sofa/type/SolidTypes.h>
#include <opencvplugin/BaseOpenCVViewer.h>
#include <sofa/type/Mat.h>

#include <Eigen/Eigen>
#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>

namespace sofa
{
namespace opencvplugin
{
namespace utils
{
class OpenCVStereoCalibrator : public core::visual::VisualManager
{
public:
    SOFA_CLASS(OpenCVStereoCalibrator, core::visual::VisualManager);

    Data<sofa::type::vector<type::Vector3>> d_obj_points;
    Data<sofa::type::vector<type::Vector2>> d_cam1_points;
    Data<sofa::type::vector<type::Vector2>> d_cam2_points;
    Data<IntrinsicMatrixData> d_cam1_intrinsicMatrix;
    Data<IntrinsicMatrixData> d_cam2_intrinsicMatrix;
    Data<sofa::type::vector<double>> d_cam1_distortionCoefficients;
    Data<sofa::type::vector<double>> d_cam2_distortionCoefficients;
    Data<type::Vec2u> d_resolution;

    Data<PoseData> d_T_12;
    Data<type::Matrix3> d_fundamentalMatrix;
    Data<type::Matrix3> d_essentialMatrix;

    DataCallback c_callback;

    OpenCVStereoCalibrator()
        : d_obj_points(initData(&d_obj_points, "obj_points", "3d positions in the object's coordinate"))
        , d_cam1_points(initData(&d_cam1_points, "cam1_points", "list of 2D points from camera 1"))
        , d_cam2_points(initData(&d_cam2_points, "cam2_points", "list of 2D points from camera 2"))
        , d_cam1_intrinsicMatrix(initData(&d_cam1_intrinsicMatrix, "cam1_intrinsicMatrix", "camera matrix calibration"))
        , d_cam2_intrinsicMatrix(initData(&d_cam2_intrinsicMatrix, "cam2_intrinsicMatrix", "camera matrix calibration"))
        , d_cam1_distortionCoefficients(initData(&d_cam1_distortionCoefficients, "cam1_distortionCoefficients", "distortion coefficients"))
        , d_cam2_distortionCoefficients(initData(&d_cam2_distortionCoefficients, "cam2_distortionCoefficients", "distortion coefficients"))
        , d_resolution(initData(&d_resolution, "resolution", "Image size"))
        , d_T_12(initData(&d_T_12, "T_12", "Pose transformation camera 1 -> 2"))
        , d_fundamentalMatrix(initData(&d_fundamentalMatrix, "fundamentalMatrix", "Fundamental matrix transformation 1 -> 2"))
        , d_essentialMatrix(initData(&d_essentialMatrix, "essentialMatrix", "Fundamental matrix transformation 1 -> 2"))
    {
        c_callback.addInputs({&d_cam1_points, &d_cam2_points});
        c_callback.addCallback(std::bind(&OpenCVStereoCalibrator::calibrate, this));
    }

    void init() override
    {
        calibrate();  // if everything is set on the first timestamp
    }

    void calibrate()
    {
        const std::vector<type::Vector2>& cam1_pts = d_cam1_points.getValue();
        const std::vector<type::Vector2>& cam2_pts = d_cam2_points.getValue();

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

        cv::Mat K1 = sofa2cv<3, 3>(d_cam1_intrinsicMatrix.getValue().getCameraMatrix());
        cv::Mat K2 = sofa2cv<3, 3>(d_cam2_intrinsicMatrix.getValue().getCameraMatrix());
        cv::Mat D1 = sofa2cv(d_cam1_distortionCoefficients.getValue());
        cv::Mat D2 = sofa2cv(d_cam2_distortionCoefficients.getValue());
        cv::Size size = cv::Size(d_resolution.getValue()[0], d_resolution.getValue()[0]);
        cv::Mat R, T, E, F, errors;

//        msg_info("OpenCVStereoCalibrator") << "Output:\n\tobj_points = " << obj_points[0] << "\n\tcam1_points[0] = " << cam1_points[0]
//                                           << "\n\tcam2_points[0] = " << cam2_points[0] << "\n\tK1 = " << K1 << "\n\tD1 = " << D1 << "\n\tK2 = " << K2
//                                           << "\n\tD2 = " << D2 << "\n\tsize = " << size;

        cv::stereoCalibrate(obj_points, cam1_points, cam2_points, K1, D1, K2, D2, size, R, T, E, F, errors);

        d_T_12.setValue(PoseData(R, T));
        type::Matrix3 essentialMat;
        cv2sofa<3, 3>(E, essentialMat);
        d_essentialMatrix.setValue(essentialMat);
        type::Matrix3 fundamentalMat;
        cv2sofa<3, 3>(F, fundamentalMat);
        d_fundamentalMatrix.setValue(fundamentalMat);
        std::cout << ("OpenCVStereoCalibrator: ") << "Calibration complete:\n\tR = " << R << "\n\tT = " << T << "\n\tF = " << F << "\n\tE = " << E
                                           << "\n\terror = " << errors << std::endl;;
    }

    void handleEvent(sofa::core::objectmodel::Event* event)
    {
        if (sofa::core::objectmodel::KeypressedEvent* ev = dynamic_cast<sofa::core::objectmodel::KeypressedEvent*>(event))
        {
            if (ev->getKey() == 'C' || ev->getKey() == 'c')
            {
                calibrate();
            }
        }
    }

};  // OpenCVProjectiveCalibrator

}  // namespace utils

}  // namespace opencvplugin

}  // namespace sofa
