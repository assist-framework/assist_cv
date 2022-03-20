#pragma once

#include <sofa/core/objectmodel/BaseObject.h>
#include <opencvplugin/BaseOpenCVData.h>
#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>
#include <Eigen/Eigen>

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

    Data<std::vector<type::Vector2> > d_out_points ;

    OpenCVContourDraw();

    void drawContour();

private :
    int v_width, v_height ;
};

}

}

}
