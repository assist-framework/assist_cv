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

namespace viewer {

class OpenCV2DViewer : public BaseOpenCVViewer {
public:

    SOFA_CLASS(OpenCV2DViewer,BaseOpenCVViewer);

    Data<type::Vec2f > d_screenPosition;
    Data<type::Vec2i > d_screenSize;

    DataCallback c_callback;

    OpenCV2DViewer()
    : d_screenPosition(initData(&d_screenPosition,"drawscreenPosition", "Viewport position"))
    , d_screenSize(initData(&d_screenSize,type::Vec2i(400,400), "drawscreenSize", "Viewport Size")) {}

    void postDrawScene(core::visual::VisualParams* /*vp*/) override {
        GLint viewport[4];
        glGetIntegerv( GL_VIEWPORT, viewport );

        if (viewport[2] == 0 || viewport[3] == 0) return;

        const type::Vec2i screenPosition = d_screenPosition.getValue();
        const type::Vec2i screenSize = d_screenSize.getValue();
        int x0 = (screenPosition[0]>=0 ? screenPosition[0] : viewport[2]+screenPosition[0]);
        int y0 = (screenPosition[1]>=0 ? screenPosition[1] : viewport[3]+screenPosition[1]);

        glViewport(x0,y0,screenSize[0],screenSize[1]);
        glScissor(x0,y0,screenSize[0],screenSize[1]);

        glEnable(GL_SCISSOR_TEST);

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT );

        glDepthMask(GL_FALSE);

        glMatrixMode(GL_PROJECTION);
        glPushMatrix();
        glLoadIdentity();

        glMatrixMode(GL_MODELVIEW);
        glPushMatrix();
        glLoadIdentity();

        type::Vector3 p1(-1,1,0);
        type::Vector3 p2(-1,-1,0);
        type::Vector3 p3(1,-1,0);
        type::Vector3 p4(1,1,0);

        drawImpl(p1,p2,p3,p4);

        glDepthMask(GL_TRUE);

        glMatrixMode(GL_PROJECTION);
        glPopMatrix();
        glMatrixMode(GL_MODELVIEW);
        glPopMatrix();

        glDisable(GL_SCISSOR_TEST);

        glViewport(viewport[0],viewport[1],viewport[2],viewport[3]);
    }
};

}

}

}
