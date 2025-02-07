#pragma once

#include <assist/opencv/data/OpenCVImageData.h>

#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/model/TaskPolicy.h>

namespace assist::opencv::utils {

/*!
 * \class OpenCV2D3DTriangulation
 * \brief Tracker to convert 2D positions to 3D
 */

class OpenCV2D3DTriangulation : public core::TaskNode {
public:

    DataLinkIn<std::vector<Vector2>> d_cam1_points;
    DataLinkIn<std::vector<Vector2>> d_cam2_points;
    DataLinkIn<assist::image::ProjectionMatrixData> d_projectionMatrix1;
    DataLinkIn<assist::image::ProjectionMatrixData> d_projectionMatrix2;
    DataLinkOut<std::vector<Vector3>> d_output;

//    Data<double> d_drawRadius;
//    Data<Vector4> d_drawColor;


    /*!
     * \fn OpenCV2D3DTriangulation()
     * \brief component constructor
     */

    OpenCV2D3DTriangulation()
    : d_cam1_points(initLink(&d_cam1_points, "cam1_points", "input 2D position"))
    , d_cam2_points(initLink(&d_cam2_points, "cam2_points", "input 2D position"))
    , d_projectionMatrix1(initLink(&d_projectionMatrix1, "projectionMatrix1", "First camera projection matrix"))
    , d_projectionMatrix2(initLink(&d_projectionMatrix2, "projectionMatrix2", "Second camera projection matrix"))
    , d_output(initLink(&d_output, "output", "output 3D position"))

//    , d_drawRadius(initData(&d_drawRadius, "drawRadius", "size of drawing (debug)"))
//    , d_drawColor(initData(&d_drawColor, Vector4(1, 1, 0, 1), "drawColor", "color of drawing (debug)"))

    {
        installTask("update",std::bind(&OpenCV2D3DTriangulation::update,this,std::placeholders::_1))
                .addRequirements(core::TaskRequirement_Connected::create({&d_cam1_points,&d_cam2_points,&d_projectionMatrix1,&d_projectionMatrix2,&d_output}))
                .addInputs(core::TaskInput_OnModification::create({&d_cam1_points,&d_cam2_points,&d_projectionMatrix1,&d_projectionMatrix2}))
                ;
    }

    void update(core::TaskEvent *)
    {
        const std::vector<Vector2>& cam1_pts = d_cam1_points.getValue();
        const std::vector<Vector2>& cam2_pts = d_cam2_points.getValue();

        if (cam1_pts.empty() || cam2_pts.empty()) return;

        if (cam1_pts.size() != cam2_pts.size())
        {
            std::cout << "Cannot calibrate with different size of 2D/3D points" << std::endl;
            return;
        }
        auto cam1_points = sofa2cv_points2f(d_cam1_points.getValue());
        auto cam2_points = sofa2cv_points2f(d_cam2_points.getValue());

        auto projection_matrix1 = sofa2cv(d_projectionMatrix1.getValue().getMatrix());
        auto projection_matrix2 = sofa2cv(d_projectionMatrix2.getValue().getMatrix());

        cv::Mat points_4d;
        cv::triangulatePoints(projection_matrix1, projection_matrix2, cam1_points, cam2_points, points_4d);

        std::vector<Vector3>& output = d_output.beginEdit();
        for (auto i = 0; i < points_4d.cols; i++)
        {
            auto point4d = points_4d.col(i);
            output.push_back(Vector3(point4d.at<float>(0), point4d.at<float>(1), point4d.at<float>(2)) / point4d.at<float>(3));
        }
        d_output.endEdit();
    }

};

}
