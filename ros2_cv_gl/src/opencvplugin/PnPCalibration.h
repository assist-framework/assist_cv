#pragma once

#include <GL/glew.h>
#include <GL/gl.h>
#include <ros2/flow/data/DataCallback.h>
#include <opencvplugin/BaseOpenCVData.h>
#include <ros2/flow/type/Mat.h>
#include <ros2/flow/gl/VisualModel.h>

#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>

namespace ros2::opencvplugin::viewer {

class PnPCalibration : public flow::gl::BaseVisualModel {
public:

    typedef Mat3x3d ImagePosition;

    Data<unsigned> d_stepPos;
    Data<unsigned> d_stepAngle;
    DataCallback c_step;

//    Data<IntrinsicMatrixData> d_intrinsic;

    PnPCalibration()
    : d_stepPos(initData(&d_stepPos, (unsigned) 5, "stepPos", "Step of drawing sphere"))
    , d_stepAngle(initData(&d_stepAngle, (unsigned) 3, "stepAngle", "Step angle for drawing sphere")) {
        c_step.addInputs({&d_stepPos,&d_stepAngle});
        c_step.addCallback(std::bind(&PnPCalibration::init,this));
    }

    void computeBBox(flow::gl::BoundingBox * bbox) {
        bbox->include(Vector3(-1,-1,-1));
        bbox->include(Vector3(1,1,1));
    }

    void init() {
        unsigned n = d_stepPos.getValue();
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


        double step_angle=2*M_PI/d_stepAngle.getValue();

        m_cameraPos.clear();
        for (unsigned i=0;i<m_vertices.size();i++) {
            Vector3 Z = - m_vertices[i];
            Z.normalize();

            Vector3 X;
            if (fabs(dot(Vector3(0,1,0),Z)) > 0.99) X = Vector3(1,0,0) - Z*dot(Vector3(1,0,0),Z);
            else X = Vector3(0,1,0) - Z*dot(Vector3(0,1,0),Z);
            X.normalize();

            Vector3 Y = cross(Z,X);
            Y.normalize();

            Quat orientation;
            orientation.fromFrame(X,Y,Z);

            for (unsigned j=0;j<=d_stepAngle.getValue();j++) {
                Quat camera_ori = orientation * Quat(Vector3(0,0,1),j*step_angle);

                m_cameraPos.push_back(Rigid(m_vertices[i],camera_ori));
            }
        }

        std::cout << "NUMBER OF PNP = " << m_cameraPos.size() << std::endl;

//        int numTriangles = 2 * n * (n - 3) + 2 * n;
//        int indices[3 * numTriangles];
//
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
        for (unsigned i=0;i<m_cameraPos.size();i++) {
            const Vector3 & pos = m_cameraPos[i].getCenter();
            const Quat & ori = m_cameraPos[i].getOrientation();

            params->drawTool()->drawSphere(pos,0.01);

            Vector3 X(1,0,0);
            Vector3 Y(0,1,0);
            Vector3 Z(0,0,1);

            params->drawTool()->drawArrow(pos,pos + ori.rotate(X)*0.1,0.01,Vector4(1,0,0,1));
            params->drawTool()->drawArrow(pos,pos + ori.rotate(Y)*0.1,0.01,Vector4(0,1,0,1));
            params->drawTool()->drawArrow(pos,pos + ori.rotate(Z)*0.1,0.01,Vector4(0,0,1,1));
        }
    }

private:
    std::vector<Vector3> m_vertices;
    std::vector<Rigid> m_cameraPos;


};

}
