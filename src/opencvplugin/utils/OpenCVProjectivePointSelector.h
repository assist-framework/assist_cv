#pragma once

#include <sofa/defaulttype/RigidTypes.h>
#include <opencvplugin/BaseOpenCVViewer.h>

#include <Eigen/Eigen>
#include <fstream>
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
class OpenCVProjectivePointSelector : public sofa::core::objectmodel::BaseObject
{
public:
    SOFA_CLASS(OpenCVProjectivePointSelector, sofa::core::objectmodel::BaseObject);

    typedef type::Mat3x3d ImagePosition;

    Data<bool> d_activated;
    Data<bool> d_draw;
    Data<ImageData> d_curr_image;
    Data<CornersData> d_corners;
    Data<std::string> d_pointsFilename;

    Data<sofa::type::RGBAColor> d_drawcolor;
    Data<sofa::type::vector<type::Vector2> > d_out_markers;
    Data<sofa::type::vector<type::Vector2> > d_out_contour;
    Data<sofa::type::vector<type::Vector2> > d_out_all;
    Data<bool> d_drawIndices;

    OpenCVProjectivePointSelector();

    void init() override;

    void draw(const core::visual::VisualParams* vparams);

    void handleEvent(sofa::core::objectmodel::Event* event);

private:
    void update_all();

    bool loadPoints();
    bool dumpPointsFile();

    void updateViewPort();

    std::vector<cv::Point> m_points;
    int v_width, v_height;
};

}  // namespace utils

}  // namespace opencvplugin

}  // namespace sofa
