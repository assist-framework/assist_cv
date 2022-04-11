#pragma once

#include <GL/glew.h>
#include <GL/gl.h>
#include <ros2/flow/DataCallback.h>
#include <opencvplugin/BaseOpenCVData.h>
#include <ros2/flow/type/Mat.h>
#include <ros2/flow/gl/VisualModel.h>

#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>

namespace ros2::opencvplugin::viewer {

class PnPCalibration : public flow::gl::BaseVisualModel {
public:

    typedef Mat3x3d ImagePosition;

    Data<unsigned> d_step;
    DataCallback c_step;

    PnPCalibration()
    : d_step(initData(&d_step, (unsigned) 1, "step", "Step of drawing sphere")) {
        c_step.addInput(&d_step);
        c_step.addCallback(std::bind(&PnPCalibration::init,this));
    }

    void computeBBox(flow::gl::BoundingBox * bbox) {
        bbox->include(Vector3(-1,-1,-1));
        bbox->include(Vector3(1,1,1));
    }

    void init() {
        unsigned n = d_step.getValue();
        float radius = 1.0;

        uint32_t numVertices = n * (n - 2) + 2;
        m_vertices.resize(numVertices);

        float phi_increment = 2.0f * M_PI / n;
        float theta_increment = M_PI / (n - 1);

        /** using polar co-ordinates to generate vertices. **/
        float phi = 0.0f;
        for (unsigned i = 0; i < n; ++i, phi += phi_increment)
        {
          float theta = theta_increment;
          for (unsigned j = 1; j < n - 1; ++j, theta += theta_increment)
          {
            float x = radius * sin(theta) * cos(phi);
            float y = radius * sin(theta) * sin(phi);
            float z = radius * cos(theta);
            m_vertices[1 + i + (j - 1) * n] = Vector3(x, y, z);
          }
        }
        m_vertices[0] = Vector3(0, 0, radius);
        m_vertices[n * (n - 2) + 1] = Vector3(0, 0, -radius);


        m_orientation.resize(m_vertices.size());
        for (unsigned i=0;i<m_vertices.size();i++) {
            Vector3 Z = - m_vertices[i];
            Z.normalize();

            Vector3 X;
            if (fabs(dot(Vector3(0,1,0),Z)) > 0.99) X = Vector3(1,0,0) - Z*dot(Vector3(1,0,0),Z);
            else X = Vector3(0,1,0) - Z*dot(Vector3(0,1,0),Z);
            X.normalize();

            Vector3 Y = cross(Z,X);
            Y.normalize();

            m_orientation[i].fromFrame(X,Y,Z);
        }



        //        /** top part of the sphere **/
        //        int idx = 0, s = 1;
        //        for (int i = 0; i < n; ++i, idx += 3)
        //        {
        //          indices[idx] = s + i;
        //          indices[idx + 1] = (i < n - 1) ? (s + i + 1) : s;
        //          indices[idx + 2] = 0;
        //        }
        //        /** bottom part of the sphere **/
        //        s = n * (n - 3) + 1;
        //        for (int i = 0; i < n; ++i, idx += 3)
        //        {
        //          indices[idx] = (i < n - 1) ? (s + i + 1) : s;
        //          indices[idx + 1] = s + i;
        //          indices[idx + 2] = n * (n - 2) + 1;
        //        }

        //        /** levels in between **/
        //        for (int j = 1; j < n - 2; ++j)
        //        {
        //          s = (j - 1) * n + 1;
        //          for (int i = 0; i < n; ++i)
        //          {
        //            indices[idx] = s + i;
        //            indices[idx + 1] = s + i + n;
        //            indices[idx + 2] = (i < n - 1) ? (s + i + 1) : s;
        //            idx += 3;
        //            indices[idx] = s + n + i;
        //            indices[idx + 1] = (i < n - 1) ? (s + n + i + 1) : s + n;
        //            indices[idx + 2] = (i < n - 1) ? (s + i + 1) : s;
        //            idx += 3;
        //          }
        //        }
        //        assert(idx == 3 * numTriangles);

    }


    void draw(const flow::gl::VisualParams * params) override {
        for (unsigned i=0;i<m_vertices.size();i++) {
            params->drawTool()->drawSphere(m_vertices[i],0.01);

            Vector3 X(1,0,0);
            Vector3 Y(0,1,0);
            Vector3 Z(0,0,1);

            params->drawTool()->drawArrow(m_vertices[i],m_vertices[i] + m_orientation[i].rotate(X)*0.1,0.01,Vector4(1,0,0,1));
            params->drawTool()->drawArrow(m_vertices[i],m_vertices[i] + m_orientation[i].rotate(Y)*0.1,0.01,Vector4(0,1,0,1));
            params->drawTool()->drawArrow(m_vertices[i],m_vertices[i] + m_orientation[i].rotate(Z)*0.1,0.01,Vector4(0,0,1,1));
        }
    }

private:
    std::vector<Vector3> m_vertices;
    std::vector<Quat> m_orientation;
};

}
