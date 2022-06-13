#pragma once

#include <opencvplugin/BaseOpenCVViewer.h>
#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>
#include <ros2/flow/data/DataCallback.h>

namespace ros2::opencvplugin::viewer {

class OpenCVViewer : public BaseOpenCVViewer {
public:

    Data<Corners> d_corners;

    OpenCVViewer()
    : d_corners(initData(&d_corners,"corners","Corner position of the image in a matrix : line 0 : origin; line 1 : X vector; line 2 Y vector"))
    {}

    Corners getCorners() override {
        return d_corners.getValue();
    }

//    void drawTransparent(const core::visual::VisualParams* /*vparams*/) {
//        if (!d_activated.getValue()) return;
//        if (d_drawcolor.getValue()[3] == 0.0) return;
//        if (d_drawcolor.getValue()[3] == 1.0) return;

//        glDepthMask(GL_FALSE);
//        ////        glDisable ( GL_ALPHA_TEST ) ;
//        ////        glDisable ( GL_DEPTH_TEST);
//        ////        glClear(GL_DEPTH_BUFFER_BIT);

//        const type::Vector3 & C = d_corners.getValue().getOrigin();
//        const type::Vector3 & X = d_corners.getValue().getX();
//        const type::Vector3 & Y = d_corners.getValue().getY();

//        type::Vector3 p1 = C;
//        type::Vector3 p2 = C + Y;
//        type::Vector3 p3 = C + X + Y;
//        type::Vector3 p4 = C + X;

//        drawImpl(p1,p2,p3,p4);

//        glDepthMask(GL_TRUE);
//        ////        glEnable ( GL_ALPHA_TEST ) ;
//        ////        glEnable ( GL_DEPTH_TEST);
//    }

};

}
