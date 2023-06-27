#pragma once

#include <assist/image/data/ImageData.h>
#include <assist/opencv/data/BaseOpenCVData.h>
#include <assist/core/model/TaskNode.h>
#include <assist/core/model/TaskEvent.h>
#include <assist/core/model/TaskPolicy.h>
#include <assist/gl/camera/BaseCamera.h>
#include <assist/gl/camera/CameraFactory.h>

namespace assist::opencv {



class OpenCVProjectionCamera : public core::TaskNode, public assist::gl::CameraContainer {
public:



    class ProjectionCamera : public assist::gl::BaseCamera {
    public:

        ProjectionCamera() {
            initName();
        }

        void setCameraName(const std::string & n) { m_name = n; }

        virtual void preDrawScene() {
            ///////////////////////// K3
            glMatrixMode(GL_PROJECTION);
            glPushMatrix();
            glLoadIdentity();
            glMultMatrixd(m_projectionMatrixOpenGL.ptr());

            glMatrixMode(GL_MODELVIEW);
            glPushMatrix();
            glLoadIdentity();
    //        if(d_depth.getValue()<0){
    //                glRotated(180,0,0,1);
    //                glRotated(180,0,1,0);

            glMultMatrixd(m_modelViewMatrixOpenGL.ptr());
        }

        void postDrawScene() {
            glMatrixMode(GL_PROJECTION);
            glPopMatrix();
            glMatrixMode(GL_MODELVIEW);
            glPopMatrix();
        }


        Mat4x4d & getProjection() { return m_projectionMatrixOpenGL; }

        Mat4x4d & getModelView() { return m_modelViewMatrixOpenGL; }

    private:
        Mat4x4d m_projectionMatrixOpenGL;
        Mat4x4d m_modelViewMatrixOpenGL;

    };

    DataLinkIn<ProjectionMatrixData> d_projection;
    Params<double> d_zNear, d_zFar;
    Params<Vec2u> d_resolution;


    OpenCVProjectionCamera()
    : d_projection(initLink(&d_projection,"projection","Link to projection matrix"))
    , d_zNear(initParams(&d_zNear,1.00, "drawzNear", "zNear in opengl rendering"))
    , d_zFar(initParams(&d_zFar,1000.00, "drawzFar", "zFar in opengl rendering"))
    , d_resolution(initParams(&d_resolution,Vec2u(800,600),"resolution", "Resolution of the image"))
    {

        m_camera = std::shared_ptr<ProjectionCamera>(new ProjectionCamera());

//        assist::gl::CameraFactory::addCamera(m_camera);
        d_name.addCallback([this]() {
            m_camera->setCameraName(d_name.getValue());
        });

        installTask(std::bind(&OpenCVProjectionCamera::updateOpenGLMatrices,this))
        .addInputs<core::TaskInput_OnEvent<core::TaskEvent_Modification> >({&d_projection});
    }



    assist::gl::BaseCamera::SPtr getCamera() { return m_camera; }

//    virtual ~OpenCVProjectionCamera() {
//        assist::gl::CameraFactory::delCamera(m_camera);
//    }

    void updateOpenGLMatrices() {
        d_projection.getValue().decompose(m_camera->getProjection(),
                                          m_camera->getModelView(),
                                          d_resolution.getValue(),
                                          d_zNear.getValue(),
                                          d_zFar.getValue());
    }

private:
    std::shared_ptr<ProjectionCamera> m_camera;
};

}
