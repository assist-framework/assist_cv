#pragma once

#include <assist/image/data/ImageData.h>
#include <assist/image/data/ProjectionTypes.h>
#include <assist/core/model/TaskNode.h>
#include <assist/core/model/TaskEvent.h>
#include <assist/core/model/TaskPolicy.h>
#include <assist/gl/camera/BaseCamera.h>
#include <assist/gl/camera/CameraFactory.h>
#include <assist/gl/GLContext.h>

namespace assist::opencv::camera {

class ProjectionCamera : public assist::gl::BaseCamera {
public:

    Params<double> d_zNear, d_zFar;
    Params<Vec2u> d_resolution;
    Params<bool> d_keepRatio;

    ProjectionCamera()
    : d_zNear(initParams(&d_zNear,1.00, "drawzNear", "zNear in opengl rendering"))
    , d_zFar(initParams(&d_zFar,1000.00, "drawzFar", "zFar in opengl rendering"))
    , d_resolution(initParams(&d_resolution,Vec2u(800,600),"resolution", "Resolution of the image"))
    , d_keepRatio(initParams(&d_keepRatio,true,"keepRatio", "Resolution of the image"))
    , m_node(core::BaseNode::WPtr())
    {
        initName();

//        d_resolution.addCallback(std::bind(&ProjectionCamera::rebuild_projection_opengl,this));
//        d_zNear.addCallback(std::bind(&ProjectionCamera::rebuild_projection_opengl,this));
//        d_zFar.addCallback(std::bind(&ProjectionCamera::rebuild_projection_opengl,this));
    }

    void setCameraName(const std::string & n) { m_name = n; }

    const std::string getFullName() override { return getClassName() + ":" + getName(); }

    const std::string getClassName() { return "ProjectionCamera"; }

    void update_gl_matrices(const Vec2i & viewPort, const gl::BoundingBox &/*simu_boox*/) override {
		double height = viewPort[1];
		double width = viewPort[0];
		if(d_keepRatio.getValue())
		{
			double camera_ratio = ((double) d_resolution.getValue()[0]) / d_resolution.getValue()[1];
			double text_ratio = width / height;

			if (text_ratio > camera_ratio)
			{
				width = height * camera_ratio;
			}
			else
			{
				height = width / camera_ratio;
			}
		}

        rebuild_projection_opengl(d_resolution.getValue()[0],d_resolution.getValue()[1]);

		glViewport(0, 0, width,height);

//        ///////////////////////// K3
//        glMatrixMode(GL_PROJECTION);
//        glPushMatrix();
//        glLoadIdentity();
//        glMultMatrixd(m_projectionMatrixOpenGL.ptr());

//        glMatrixMode(GL_MODELVIEW);
//        glPushMatrix();
//        glLoadIdentity();
////        if(d_depth.getValue()<0){
////                glRotated(180,0,0,1);
////                glRotated(180,0,1,0);

//        glMultMatrixd(m_modelViewMatrixOpenGL.ptr());
    }

    void postDrawScene() {
        glMatrixMode(GL_PROJECTION);
        glPopMatrix();
        glMatrixMode(GL_MODELVIEW);
        glPopMatrix();
    }

    void rebuild_projection_opengl(unsigned w,unsigned h) {
        image::ProjectionMatrixData::build_opengl_projection_matrix(cvK,
                                                             getProjectionMatrix(),
                                                             w,h,
                                                             d_zNear.getValue(),
                                                             d_zFar.getValue());
    }

    void rebuild_modelview_opengl() {
		image::ProjectionMatrixData::build_opengl_modelview_matrix(Pcam,Rcam,
                                                            getModelViewMatrix());
    }

    void decompose(const image::ProjectionMatrixData & m) {
        m.decompose(Pcam,Rcam,cvK);
//        rebuild_projection_opengl();
        rebuild_modelview_opengl();
    }

    Quat getOrientation() const {
        Quat q;
        q.fromMatrix(Rcam);
        return q;
    }

    virtual Vector3 getPosition() const {
        return Pcam;
    }

    virtual void setOrientation(const Quat & ) override {}

    virtual void setPosition(const Vector3 &) override {}

    virtual void resetCamera() {}

    core::BaseNode::WPtr getNode() override { return m_node; }

    void setNode(core::BaseNode::WPtr n) { m_node = n; }

private:
//    Mat4x4d m_projectionMatrixOpenGL;
//    Mat4x4d m_modelViewMatrixOpenGL;
    Mat3x3d cvK;
    Vector3 Pcam;
    Mat3x3d Rcam;
    core::BaseNode::WPtr m_node;
};

class OpenCVProjectionCamera : public assist::gl::CameraTaskNode {
public:

    DataLinkIn<image::ProjectionMatrixData> d_projection;
    DataLinkIn<Vec2u> d_resolution;
    Params<bool> d_keepRatio;

    OpenCVProjectionCamera()
    : d_projection(initLink(&d_projection,"projection","Link to projection matrix"))
    , d_resolution(initLink(&d_resolution,"resolution","Link to projection matrix"))
    , d_keepRatio(initParams(&d_keepRatio,"keepRatio","Link to projection matrix"))
    {

        m_camera = std::shared_ptr<ProjectionCamera>(new ProjectionCamera());

        d_name.addCallback([this]() {
            m_camera->setCameraName(d_name.getValue());
        });

		d_keepRatio.addCallback([this](){m_camera->d_keepRatio.setValue(d_keepRatio.getValue());});

        installTask("changetResolution", [this](core::TaskEvent *){
            m_camera->d_resolution.setValue(d_resolution.getValue());
        })
        .addInputs(core::TaskInput_OnModification::create({&d_resolution}))
        .addInputs(core::TaskInput_OnConnection::create({&d_resolution}));

        installTask("updateOpenGLMatrices", std::bind(&OpenCVProjectionCamera::updateOpenGLMatrices,this,std::placeholders::_1))
        .addInputs(core::TaskInput_OnModification::create({&d_projection}))
        .addInputs(core::TaskInput_OnConnection::create({&d_projection}));
    }

    assist::gl::BaseCamera::SPtr getCamera() { return m_camera; }

    assist::gl::BaseCamera::SPtr createCamera()
    {
        return 0;
    }

    void updateOpenGLMatrices(core::TaskEvent *) {
        m_camera->decompose(d_projection.getValue());
    }

    void setCameraNode(core::BaseNode::WPtr node) override {
        m_camera->setNode(node);
    }

private:
    std::shared_ptr<ProjectionCamera> m_camera;
};

}
