#pragma once

#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>
#include <string>
#include <stdio.h>
#include <sofa/type/Quat.h>
#include <opencvplugin/utils/OpenCVContourDraw.h>
#include <opencvplugin/utils/OpenCVMouseEvents.h>

namespace sofa {

namespace opencvplugin {

namespace utils {

OpenCVContourDraw::OpenCVContourDraw()
: d_draw( initData(&d_draw,true, "draw","boolean for drawing selected points"))
, d_imagePosition(initData(&d_imagePosition,"imagePosition", "Image position"))
, d_curr_image(initData(&d_curr_image, "imageCurr", "Current image"))
, d_out_points(initData(&d_out_points, "contour", "contour's selected points"))
{
    c_curr_image.addInputs({&d_curr_image});
    c_curr_image.addCallback(std::bind(&OpenCVContourDraw::drawContour, this));

//    int viewport[4] ;
//    glGetIntegerv( GL_VIEWPORT, viewport );
//    v_width = viewport[2] ;
//    v_height = viewport[3] ;
}

void OpenCVContourDraw::drawContour()
{
    std::vector<type::Vector2> pts = d_out_points.getValue() ;
    if (pts.size() <= 2) {
        return ;
    }
    cv::Mat outmat ;
    d_curr_image.getValue().getImage().copyTo(outmat);
    for (size_t i = 0 ; i < pts.size() - 1 ; ++i) {
        type::Vector2 pt1 = pts[i], pt2 = pts[i+1] ;
        cv::line(outmat,
                 cv::Point(pt1[1], pt1[0]),
                 cv::Point(pt2[1], pt2[0]),
                 cv::Scalar(94, 206, 165, 255), 2) ;
    }
    cv::line(outmat,
             cv::Point(pts[0][1], pts[0][0]),
             cv::Point(pts.back()[1], pts.back()[0]),
             cv::Scalar(94, 206, 165, 255), 2) ;
    d_curr_image.setValue(outmat);
}

}

}

}
