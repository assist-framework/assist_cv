#pragma once

#include <ros2/flow/BaseObject.h>

#include <Eigen/Eigen>
#include <fstream>
#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>

namespace ros2::opencvplugin::utils {

class OpenCVProjectivePointSelector : public flow::BaseObject {
public:

    typedef Mat3x3d ImagePosition;

    Data<bool> d_activated;
    Data<bool> d_draw;
    Data<cv::Mat> d_curr_image;
    Data<CornersData> d_corners;
    Data<std::string> d_pointsFilename;

    Data<Vector4> d_drawcolor;
    Data<std::vector<Vector2> > d_out_markers;
    Data<std::vector<Vector2> > d_out_contour;
    Data<std::vector<Vector2> > d_out_all;
    Data<bool> d_drawIndices;

    OpenCVProjectivePointSelector();

    void init() override;

private:
    void update_all();

    bool loadPoints();
    bool dumpPointsFile();

    std::vector<cv::Point> m_points;
    int v_width, v_height;
};

}
