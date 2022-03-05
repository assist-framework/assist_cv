#pragma once

#include <sofa/core/objectmodel/KeypressedEvent.h>
#include <sofa/type/RigidTypes.h>
//#include <sofa/type/SolidTypes.h>
#include <opencvplugin/BaseOpenCVViewer.h>
#include <sofa/type/Mat.h>

#include <Eigen/Eigen>
#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>

#if CV_MAJOR_VERSION >= 3
namespace cv
{
template <typename T>
using vector = std::vector<T>;
}
#endif

namespace sofa
{
namespace opencvplugin
{
namespace utils
{
class OpenCVFindFundamentalMatrix : public core::visual::VisualManager
{
public:
    SOFA_CLASS(OpenCVFindFundamentalMatrix, core::visual::VisualManager);

    Data<sofa::type::vector<type::Vector2>> d_cam1_points;
    Data<sofa::type::vector<type::Vector2>> d_cam2_points;

    Data<type::Matrix3> d_fundamentalMatrix;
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
        const std::vector<type::Vector2>& cam1_pts = d_cam1_points.getValue();
        const std::vector<type::Vector2>& cam2_pts = d_cam2_points.getValue();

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

        type::Matrix3 fundamentalMat;
        cv2sofa<3, 3>(F, fundamentalMat);
        d_fundamentalMatrix.setValue(fundamentalMat);
        std::cout << "OpenCVFindFundamentalMatrix: " << "Fundamental Matrix found:\n\tF = " << F;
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
