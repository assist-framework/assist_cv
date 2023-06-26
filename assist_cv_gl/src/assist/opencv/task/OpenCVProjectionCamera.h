#pragma once

#include <assist/image/data/ImageData.h>
#include <assist/opencv/data/BaseOpenCVData.h>
#include <assist/core/model/TaskNode.h>
#include <assist/gl/camera/BaseCamera.h>
#include <assist/gl/camera/CameraFactory.h>

namespace assist::opencv {



class OpenCVProjectionCamera : public core::TaskNode, public assist::gl::CameraContainer {
public:

    DataLinkIn<ProjectionMatrixData> d_projection;

    class ProjectionCamera : public assist::gl::BaseCamera {
    public:

        ProjectionCamera() {
            initName();
        }

        void setCameraName(const std::string & n) { m_name = n; }

    };

    OpenCVProjectionCamera()
    : d_projection(initLink(&d_projection,"projection","Link to projection matrix")){

        m_camera = std::shared_ptr<ProjectionCamera>(new ProjectionCamera());

//        assist::gl::CameraFactory::addCamera(m_camera);
        d_name.addCallback([this]() {
            m_camera->setCameraName(d_name.getValue());
        });
    }



    assist::gl::BaseCamera::SPtr getCamera() { return m_camera; }

//    virtual ~OpenCVProjectionCamera() {
//        assist::gl::CameraFactory::delCamera(m_camera);
//    }

private:
    std::shared_ptr<ProjectionCamera> m_camera;
};

}
