#pragma once

#include <opencvplugin/BaseOpenCVViewer.h>

#include <opencv2/highgui.hpp>

#include <opencv2/opencv.hpp>
#include <sofa/core/objectmodel/DataCallback.h>

namespace sofa {

namespace opencvplugin {

namespace viewer {

class OpenCVViewer : public BaseOpenCVViewer {
public:

    SOFA_CLASS(OpenCVViewer,BaseOpenCVViewer);

    Data<CornersData> d_corners;

    OpenCVViewer()
    : d_corners(initData(&d_corners,CornersData(
                type::Vector3(0,0,0),
                type::Vector3(1,0,0),
                type::Vector3(0,1,0)
            ),"corners","Corner position of the image in a matrix : line 0 : origin; line 1 : X vector; line 2 Y vector"))
    {}

    void computeBBox(const core::ExecParams*  /*params*/, bool /*onlyVisible*/) override {
        if (!d_activated.getValue()) return;
        const type::Vector3 & C = d_corners.getValue().getOrigin();
        const type::Vector3 & X = d_corners.getValue().getX();
        const type::Vector3 & Y = d_corners.getValue().getY();

        sofa::type::BoundingBox b;

        b.include(C);
        b.include(C+X);
        b.include(C+X+Y);
        b.include(C+Y);

        this->f_bbox.setValue(b);
    }

    void draw(const core::visual::VisualParams* /*vparams*/) override {
        if (!d_activated.getValue()) return;
        if (d_drawcolor.getValue()[3] == 0.0) return;
        if (d_drawcolor.getValue()[3] != 1.0) return;

        const type::Vector3 & C = d_corners.getValue().getOrigin();
        const type::Vector3 & X = d_corners.getValue().getX();
        const type::Vector3 & Y = d_corners.getValue().getY();

        type::Vector3 p1 = C;
        type::Vector3 p2 = C + Y;
        type::Vector3 p3 = C + X + Y;
        type::Vector3 p4 = C + X;

        drawImpl(p1,p2,p3,p4);
    }

    void drawTransparent(const core::visual::VisualParams* /*vparams*/) override {
        if (!d_activated.getValue()) return;
        if (d_drawcolor.getValue()[3] == 0.0) return;
        if (d_drawcolor.getValue()[3] == 1.0) return;

        glDepthMask(GL_FALSE);
        ////        glDisable ( GL_ALPHA_TEST ) ;
        ////        glDisable ( GL_DEPTH_TEST);
        ////        glClear(GL_DEPTH_BUFFER_BIT);

        const type::Vector3 & C = d_corners.getValue().getOrigin();
        const type::Vector3 & X = d_corners.getValue().getX();
        const type::Vector3 & Y = d_corners.getValue().getY();

        type::Vector3 p1 = C;
        type::Vector3 p2 = C + Y;
        type::Vector3 p3 = C + X + Y;
        type::Vector3 p4 = C + X;

        drawImpl(p1,p2,p3,p4);

        glDepthMask(GL_TRUE);
        ////        glEnable ( GL_ALPHA_TEST ) ;
        ////        glEnable ( GL_DEPTH_TEST);
    }

};

}

}

}
