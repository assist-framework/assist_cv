#include <qopengl.h>
#include <sofa/core/ObjectFactory.h>
#include <sofa/core/objectmodel/KeypressedEvent.h>
#include <sofa/core/visual/VisualParams.h>
#include <opencvplugin/BaseOpenCVData.h>
#include <sofa/type/Mat.h>

#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>
#include <vector>

namespace sofa
{
namespace opencvplugin
{
namespace tracker
{
/*!
 * \class OpenCV2D3DTriangulation
 * \brief Tracker to convert 2D positions to 3D
 */
class OpenCV2D3DTriangulation : public sofa::core::objectmodel::BaseObject
{
public:
    SOFA_CLASS(OpenCV2D3DTriangulation, sofa::core::objectmodel::BaseObject);

    Data<sofa::type::vector<type::Vector2>> d_cam1_points;
    Data<sofa::type::vector<type::Vector2>> d_cam2_points;
    Data<ProjectionMatrixData> d_projectionMatrix1;
    Data<ProjectionMatrixData> d_projectionMatrix2;
    Data<sofa::type::vector<type::Vector3>> d_output;

    Data<double> d_drawRadius;
    Data<sofa::type::RGBAColor> d_drawColor;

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
        , d_drawColor(initData(&d_drawColor, sofa::type::RGBAColor(1, 1, 0, 1), "drawColor", "color of drawing (debug)"))
    {
        c_callback.addInputs({&d_cam1_points, &d_cam2_points, &d_projectionMatrix1, &d_projectionMatrix2});
        c_callback.addCallback(std::bind(&OpenCV2D3DTriangulation::update, this));
    }

    void update()
    {
        const std::vector<type::Vector2>& cam1_pts = d_cam1_points.getValue();
        const std::vector<type::Vector2>& cam2_pts = d_cam2_points.getValue();

        if (cam1_pts.empty() || cam2_pts.empty()) return;

        if (cam1_pts.size() != cam2_pts.size())
        {
            msg_warning("OpenCV2D3DTriangulation") << "Cannot calibrate with different size of 2D/3D points";
            return;
        }
        auto cam1_points = sofa2cv_points2f(d_cam1_points.getValue());
        auto cam2_points = sofa2cv_points2f(d_cam2_points.getValue());

        auto projection_matrix1 = sofa2cv(d_projectionMatrix1.getValue().getMatrix());
        auto projection_matrix2 = sofa2cv(d_projectionMatrix2.getValue().getMatrix());

        cv::Mat points_4d;
        cv::triangulatePoints(projection_matrix1, projection_matrix2, cam1_points, cam2_points, points_4d);

        type::vector<type::Vector3>& output = *d_output.beginEdit();
        for (auto i = 0; i < points_4d.cols; i++)
        {
            auto point4d = points_4d.col(i);
            output.push_back(type::Vector3(point4d.at<float>(0), point4d.at<float>(1), point4d.at<float>(2)) / point4d.at<float>(3));
        }
        d_output.endEdit();
    }

#ifdef NOT_COMPILING
    void draw(const core::visual::VisualParams* vparams)
    {
        if (d_drawRadius.getValue() == 0.0) return;
        for (const auto point : d_output.getValue())
        {
            vparams->drawTool()->drawSphere(point, d_drawRadius.getValue(), d_drawColor.getValue());
        }
    }
#endif

    void handleEvent(sofa::core::objectmodel::Event* event)
    {
        if (sofa::core::objectmodel::KeypressedEvent* ev = dynamic_cast<sofa::core::objectmodel::KeypressedEvent*>(event))
        {
            if (ev->getKey() == 'C' || ev->getKey() == 'c')
            {
                update();
            }
        }
    }
};

}  // namespace tracker

}  // namespace opencvplugin

}  // namespace sofa
