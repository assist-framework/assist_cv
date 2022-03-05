#pragma once

#include <opencvplugin/BaseOpenCVStreamer.h>
#include <opencv2/opencv.hpp>
#include <stdio.h>
#include <string>
#include <sofa/type/Mat.h>
#include <qopengl.h>
#include <sofa/simulation/VisualVisitor.h>

namespace sofa {

namespace opencvplugin {

namespace streamer {

#ifdef NOT_COMPILING
/**
 * \class OpenCVOpenGlStreamer
 * Streams openGL view to cv::Mat images
 */
class OpenCVOpenGlStreamer : public BaseOpenCVStreamer {
public:

    SOFA_CLASS(OpenCVOpenGlStreamer,BaseOpenCVStreamer);

    Data<bool> d_positionCamera;
    Data<ProjectionMatrixData> d_projectionMatrix;
    Data<double> d_zNear, d_zFar;

    /*!
    * \fn OpenCVOpenGlStreamer()
    * \brief Class default constructor
    */
    OpenCVOpenGlStreamer()
    : d_positionCamera(initData(&d_positionCamera, "positionCamera", "Activate the positioning of the camera"))
    , d_projectionMatrix(initData(&d_projectionMatrix, "projectionMatrix", "Model view matrix from whuch the rendering will be performed"))
    , d_zNear(initData(&d_zNear,1.00, "drawzNear", "zNear in opengl rendering"))
    , d_zFar(initData(&d_zFar,1000.00, "drawzFar", "zFar in opengl rendering")) {
        m_dirty = true;
    }

    /*!
     * \fn void update ()
     * \brief sets flag to notify about change in projection/modelview matrix
     */
    void update () override {
        m_dirty = true ;
    }

    //Not used for this component the update on the image will be performed in the draw method
    virtual void decodeImage(cv::Mat & /*img*/) {}

//    /*!
//    * \fn void decodeImage(cv::Mat & img)
//    * \brief Copy image to img cv::Mat
//    * \param[out] img : output image
//    */
//    void decodeImage(cv::Mat & img) override {
//        matFromViewport();
//        m_image.copyTo(img);
//    }

    void preDrawScene(core::visual::VisualParams* vp) override {
        if (! m_dirty) return;
        m_dirty = false;

        GLint viewport[4];
        glGetIntegerv( GL_VIEWPORT, viewport );

        unsigned width = viewport[2];
        unsigned height = viewport[3]; //*/

        if (d_positionCamera.getValue()) {
            type::Mat4x4d projectionMatrixOpenGL;
            type::Mat4x4d modelViewMatrixOpenGL;

            d_projectionMatrix.getValue().decompose(projectionMatrixOpenGL,modelViewMatrixOpenGL,
                                                    d_resolution.getValue(),
                                                    d_zNear.getValue(),d_zFar.getValue());

            ///////////////////////// K3
            glMatrixMode(GL_PROJECTION);
            glPushMatrix();
            glLoadIdentity();
            glMultMatrixd(projectionMatrixOpenGL.ptr());

            glMatrixMode(GL_MODELVIEW);
            glPushMatrix();
            glLoadIdentity();

            glMultMatrixd(modelViewMatrixOpenGL.ptr());
        }

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT );

        //declared visual params in function
//        core::visual::VisualParams vp;
        vp->pass() = core::visual::VisualParams::Std;
        simulation::VisualDrawVisitor vdv( vp );
    //    vdv.setTags(this->getTags());
        vdv.execute ( getContext() );
        vp->pass() = core::visual::VisualParams::Transparent;
        simulation::VisualDrawVisitor vdvt( vp );
    //    vdvt.setTags(this->getTags());
        vdvt.execute ( getContext() );

        setImage(width,height);

        if (d_positionCamera.getValue()) {
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT );

            glMatrixMode(GL_PROJECTION);
            glPopMatrix();
            glMatrixMode(GL_MODELVIEW);
            glPopMatrix();

        } else {
            type::Mat4x4d mvm;
            glGetDoublev(GL_MODELVIEW_MATRIX, mvm.ptr());
            ProjectionMatrixData P(mvm);
            d_projectionMatrix.setValue(mvm);

            type::Vec2u res(width,height);
            d_resolution.setValue(res);
        }
    }

//    void postDrawScene(core::visual::VisualParams* vp) override {
//        if (d_positionCamera.getValue()) return;

//        GLint viewport[4];
//        glGetIntegerv( GL_VIEWPORT, viewport );

//        unsigned width = viewport[2];
//        unsigned height = viewport[3]; //*/

////        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT );

////        //declared visual params in function
//////        core::visual::VisualParams vp;
////        vp->pass() = core::visual::VisualParams::Std;
////        simulation::VisualDrawVisitor vdv( vp );
////    //    vdv.setTags(this->getTags());
////        vdv.execute ( getContext() );
////        vp->pass() = core::visual::VisualParams::Transparent;
////        simulation::VisualDrawVisitor vdvt( vp );
////    //    vdvt.setTags(this->getTags());
////        vdvt.execute ( getContext() );

//        setImage(width,height);
//    }

    void setImage(unsigned width,unsigned height)  {
        // Initialise a Mat to contain the image
        cv::Mat img = cv::Mat::zeros(height, width, CV_8UC3);

        //use fast 4-byte alignment (default anyway) if possible
        glPixelStorei(GL_PACK_ALIGNMENT, (img.step & 3) ? 1 : 4);

        //set length of one complete row in destination data (doesn't need to equal img.cols)
        glPixelStorei(GL_PACK_ROW_LENGTH, img.step/img.elemSize());

        // Read Image from buffer
        glReadPixels(0,0, img.cols, img.rows, GL_RGB, GL_UNSIGNED_BYTE,img.data);

        ImageData & imgd = *d_image.beginEdit();

        // Process buffer so it matches correct format and orientation
        cv::Mat tempImage;
        cv::cvtColor(img, tempImage, cv::COLOR_BGR2RGBA);
        cv::flip(tempImage, imgd.getImage(), 0);

//        if (d_resolution.getValue()[0] != width ||
//            d_resolution.getValue()[1] != height)
//            d_resolution.setValue(type::Vec2u(imgd.width(),imgd.height()));

        d_image.endEdit();
    }

private :
    bool m_dirty;
};
#endif

}

}

}
