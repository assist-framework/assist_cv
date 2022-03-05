#pragma once

#include <sofa/core/objectmodel/KeypressedEvent.h>
#include <sofa/helper/AdvancedTimer.h>
#include <sofa/core/visual/VisualParams.h>
#include <sofa/simulation/VisualVisitor.h>

#include <opencv2/highgui.hpp>

#include <opencv2/opencv.hpp>
#include <string>
#include <stdio.h>
#include <qmath.h>
#include <sofa/type/Quat.h>

#include <sofa/core/objectmodel/MouseEvent.h>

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

    int viewport[4] ;
    glGetIntegerv( GL_VIEWPORT, viewport );
    v_width = viewport[2] ;
    v_height = viewport[3] ;

	f_listening.setValue(true);
}

void OpenCVContourDraw::draw(const core::visual::VisualParams* vparams) {
    type::Vector3 C = d_imagePosition.getValue()[0];
    type::Vector3 X = d_imagePosition.getValue()[1];
    type::Vector3 Y = d_imagePosition.getValue()[2];
    int
        w = d_curr_image.getValue().getImage().cols,
        h = d_curr_image.getValue().getImage().rows ;

    /// draw init points
    if (f_listening.getValue()) {
        for (const type::Vector2 & pt : d_out_points.getValue()) {
            sofa::type::Vector3 point = C + X * (pt[1]/(double)w) + Y * (pt[0]/(double)h) ;
            vparams->drawTool()->drawSphere(point, 0.0038);
//            vparams->drawTool()->drawPoint(point, sofa::type::RGBAColor (0, 0, 255, 0)) ;
        }
    }
}

void OpenCVContourDraw::drawContour()
{
    sofa::type::vector<type::Vector2> pts = d_out_points.getValue() ;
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

void OpenCVContourDraw::handleEvent(sofa::core::objectmodel::Event *event) {
    if (sofa::core::objectmodel::KeypressedEvent * ev = dynamic_cast<sofa::core::objectmodel::KeypressedEvent*>(event)){
        if (ev->getKey() == 'b' || ev->getKey() == 'B') {
            f_listening.setValue(!f_listening.getValue());
        }
        if (ev->getKey() == 'z' || ev->getKey() == 'Z') {
            sofa::type::vector<type::Vector2> & points = *d_out_points.beginEdit() ;
            if (points.size() > 0) {
                points.pop_back() ;
            }
            d_out_points.endEdit();
        }
    }

    if (sofa::core::objectmodel::MouseEvent * ev = dynamic_cast<sofa::core::objectmodel::MouseEvent*>(event)){
        static bool rdown = false ;
        static int num = 0 ;
        if (ev->getState() == sofa::core::objectmodel::MouseEvent::LeftPressed) {
        // save point coordinates
            sofa::type::vector<type::Vector2> & points = *d_out_points.beginEdit() ;
            int x = ((double)ev->getPosX()/(double)v_width) * d_curr_image.getValue().getImage().cols,
                y = ((double)ev->getPosY()/(double)v_height)* d_curr_image.getValue().getImage().rows ;
            points.push_back(type::Vector2(y, x));
            d_out_points.endEdit();
//             std::cout << "left : " << x << "," << y << std::endl ;
        } else if (ev->getState() == sofa::core::objectmodel::MouseEvent::Move) {
        // mouse moved
            if (rdown && num++ % 5 == 0) {
            // save point coordinates
                sofa::type::vector<type::Vector2> & points = *d_out_points.beginEdit() ;
                int x = ((double)ev->getPosX()/(double)v_width) * d_curr_image.getValue().getImage().cols,
                    y = ((double)ev->getPosY()/(double)v_height)* d_curr_image.getValue().getImage().rows ;
                points.push_back(type::Vector2(y, x));
                d_out_points.endEdit();
            }
        } else if (ev->getState() == sofa::core::objectmodel::MouseEvent::RightPressed) {
            rdown = !rdown ;
        } else if (ev->getState() == sofa::core::objectmodel::MouseEvent::RightReleased) {
            num = 0 ;
            rdown = !rdown ;
        }
        drawContour();
    }
}

}

}

}
