#include <assist/core/ObjectFactory.h>
#include <assist/opencv/data/BaseOpenCVData.h>
#include <assist/core/type/Mat.h>

#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>
#include <vector>

namespace assist::opencv::tracker {

/*!
 * \class OpenCV2D3DTriangulation
 * \brief Tracker to convert 2D positions to 3D
 */
class OpenCV2D3DTriangulation : public core::BaseObject {
public:

    Data<std::vector<Vector2>> d_cam1_points;
    Data<std::vector<Vector2>> d_cam2_points;
    Data<ProjectionMatrixData> d_projectionMatrix1;
    Data<ProjectionMatrixData> d_projectionMatrix2;
    Data<std::vector<Vector3>> d_output;

    Data<double> d_drawRadius;
    Data<Vector4> d_drawColor;

    DataCallback c_callback;

    /*!
     * \fn OpenCV2D3DTriangulation()
     * \brief component constructor
     */
    OpenCV2D3DTriangulation()
    : d_cam1_points(initData(&d_cam1_points, "cam1_points", "input 2D position"))
    , d_cam2_points(initData(&d_cam2_points, "cam2_points", "input 2D position"))
    , d_projectionMatrix1(initData(&d_projectionMatrix1, "projectionMatrix1", "First camera projection matrix"))
    , d_projectionMatrix2(initData(&d_projectionMatrix2, "projectionMatrix2", "Second camera projection matrix"))
    , d_output(initData(&d_output, "output", "output 3D position"))
    , d_drawRadius(initData(&d_drawRadius, "drawRadius", "size of drawing (debug)"))
    , d_drawColor(initData(&d_drawColor, Vector4(1, 1, 0, 1), "drawColor", "color of drawing (debug)"))
    {
        c_callback.addInputs({&d_cam1_points, &d_cam2_points, &d_projectionMatrix1, &d_projectionMatrix2});
        c_callback.addCallback(std::bind(&OpenCV2D3DTriangulation::update, this));
    }

    void update()
    {
        const std::vector<Vector2>& cam1_pts = d_cam1_points.getValue();
        const std::vector<Vector2>& cam2_pts = d_cam2_points.getValue();

        if (cam1_pts.empty() || cam2_pts.empty()) return;

        if (cam1_pts.size() != cam2_pts.size())
        {
            sout << "Cannot calibrate with different size of 2D/3D points" << sendl;
            return;
        }
        auto cam1_points = sofa2cv_points2f(d_cam1_points.getValue());
        auto cam2_points = sofa2cv_points2f(d_cam2_points.getValue());

        auto projection_matrix1 = sofa2cv(d_projectionMatrix1.getValue().getMatrix());
        auto projection_matrix2 = sofa2cv(d_projectionMatrix2.getValue().getMatrix());

        cv::Mat points_4d;
        cv::triangulatePoints(projection_matrix1, projection_matrix2, cam1_points, cam2_points, points_4d);

        std::vector<Vector3>& output = *d_output.beginEdit();
        for (auto i = 0; i < points_4d.cols; i++)
        {
            auto point4d = points_4d.col(i);
            output.push_back(Vector3(point4d.at<float>(0), point4d.at<float>(1), point4d.at<float>(2)) / point4d.at<float>(3));
        }
        d_output.endEdit();
    }

};

}
