#pragma once

#include <ros2/flow/BaseObject.h>
#include <opencvplugin/BaseOpenCVData.h>
#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>
#include <Eigen/Eigen>

namespace ros2::opencvplugin::utils {

class OpenCVContourDraw : public flow::BaseObject {
public:

    typedef Mat3x3d ImagePosition;

    Data<bool>  d_draw;
    Data<ImagePosition> d_imagePosition;
    Data<image::ImageData> d_curr_image;
    DataCallback c_curr_image ;

    Data<std::vector<Vector2> > d_out_points ;

    OpenCVContourDraw();

    void drawContour();

private :
    int v_width, v_height ;
};

}
