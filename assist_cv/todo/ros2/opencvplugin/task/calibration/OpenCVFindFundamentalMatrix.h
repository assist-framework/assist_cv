#pragma once

#include <assist/core/type/Mat.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/BaseObject.h>
#include <assist/core/data/DataCallback.h>
#include <assist/opencv/data/BaseOpenCVData.h>

#include <Eigen/Eigen>
#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>

namespace assist::opencv::utils {

class OpenCVFindFundamentalMatrix : public core::BaseObject {
public:

    Data<std::vector<Vector2>> d_cam1_points;
    Data<std::vector<Vector2>> d_cam2_points;

    Data<Matrix3> d_fundamentalMatrix;
    DataCallback c_callback;

    OpenCVFindFundamentalMatrix()
        : d_cam1_points(initData(&d_cam1_points, "cam1_points", "list of 2D points from camera 1"))
        , d_cam2_points(initData(&d_cam2_points, "cam2_points", "list of 2D points from camera 2"))
        , d_fundamentalMatrix(initData(&d_fundamentalMatrix, "fundamentalMatrix", "Fundamental matrix transformation 1 -> 2"))
    {
        c_callback.addInputs({&d_cam1_points, &d_cam2_points});
        c_callback.addCallback(std::bind(&OpenCVFindFundamentalMatrix::calibrate, this));
    }

    void init() override
    {
        calibrate();  // if everything is set on the first timestamp
    }

    void calibrate()
    {
        const std::vector<Vector2>& cam1_pts = d_cam1_points.getValue();
        const std::vector<Vector2>& cam2_pts = d_cam2_points.getValue();

        if (cam1_pts.empty() || cam2_pts.empty()) return;

        if (cam1_pts.size() != cam2_pts.size() || cam2_pts.size() < 8)
        {
            std::cout << "OpenCVFindFundamentalMatrix:" << "Cannot calibrate with different size of 2D/3D points";
            return;
        }
        cv::vector<cv::Point2f> cam1_points, cam2_points;
        cam1_points = sofa2cv_points2f(d_cam1_points.getValue());
        cam2_points = sofa2cv_points2f(d_cam2_points.getValue());

        cv::Mat F = cv::findFundamentalMat(cam1_points, cam2_points);

        Matrix3 fundamentalMat;
        cv2sofa<3, 3>(F, fundamentalMat);
        d_fundamentalMatrix.setValue(fundamentalMat);
//        std::cout << "OpenCVFindFundamentalMatrix: " << "Fundamental Matrix found:\n\tF = " << F;
    }

};  // OpenCVProjectiveCalibrator

}
