#pragma once

#include <assist/core/BaseObject.h>
#include <assist/opencv/data/BaseOpenCVData.h>
#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>
#include <Eigen/Eigen>

namespace assist::opencv::utils {

class OpenCVContourDraw : public core::BaseObject {
public:

    typedef Mat3x3d ImagePosition;

    Data<bool>  d_draw;
    Data<ImagePosition> d_imagePosition;
    image::DataImage d_curr_image;
    DataCallback c_curr_image ;

    Data<std::vector<Vector2> > d_out_points ;

    OpenCVContourDraw();

    void drawContour();

private :
    int v_width, v_height ;
};

}
