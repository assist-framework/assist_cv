#pragma once

#include <opencvplugin/BaseOpenCVViewer.h>

#include <opencv2/highgui.hpp>

#include <opencv2/opencv.hpp>
#include <Eigen/Eigen>
#include <sofa/defaulttype/RigidTypes.h>

#if CV_MAJOR_VERSION >= 3
namespace cv
{
  template<typename T> using vector=std::vector<T>;
}
#endif

namespace sofa {

namespace opencvplugin {

namespace utils {

class OpenCVContourDraw : public sofa::core::objectmodel::BaseObject {
public:

    SOFA_CLASS(OpenCVContourDraw,sofa::core::objectmodel::BaseObject);

    typedef type::Mat3x3d ImagePosition;

    Data<bool>  d_draw;
    Data<ImagePosition> d_imagePosition;
    Data<ImageData> d_curr_image;
    DataCallback c_curr_image ;

    Data<sofa::type::vector<type::Vector2> > d_out_points ;

    OpenCVContourDraw();

    void draw(const core::visual::VisualParams* vparams);

    void handleEvent(sofa::core::objectmodel::Event *event);
    void drawContour();

private :
    int v_width, v_height ;
};

}

}

}
