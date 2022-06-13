#pragma once

#include <GL/glew.h>
#include <GL/gl.h>
#include <ros2/flow/data/DataCallback.h>
#include <opencvplugin/BaseOpenCVData.h>
#include <ros2/flow/type/Mat.h>
#include <ros2/flow/gl/VisualModel.h>

#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>

#define TEXTURE_UNASSIGNED ((unsigned)-1)

namespace ros2::opencvplugin::viewer {
/*!
 * \class BaseOpenCVViewer
 * \brief Basic viewing component for opencv components
 */

class Corners {
public:
    Corners() : m_origin(0,0,0), m_X(1,0,0), m_Y(0,1,0) {}

    Corners(Vector3 O, Vector3 X, Vector3 Y) : m_origin(O), m_X(X), m_Y(Y) {}

    friend std::istream& operator>>(std::istream& in, Corners& d) {
        in >> d.m_origin >> d.m_X >> d.m_Y;
        return in;
    }

    friend std::ostream& operator<<(std::ostream& out, const Corners& d) {
        out << d.m_origin << " " << d.m_X << " " << d.m_Y;
        return out;
    }

    const Vector3& getOrigin() const { return m_origin; }

    const Vector3& getX() const { return m_X; }

    const Vector3& getY() const { return m_Y; }

   private:
    Vector3 m_origin, m_X, m_Y;
};

class BaseOpenCVViewer : public flow::gl::BaseVisualModel {
public:

    typedef Mat3x3d ImagePosition;

    Data<cv::Mat> d_image;
    DataCallback c_image;
    Data<Vector4> d_drawcolor;
    Data<bool> d_activated;

    BaseOpenCVViewer()
    : d_image(initData(&d_image, "image", "this"))
    , d_drawcolor(initData(&d_drawcolor, Vector4(1.0f, 1.0f, 1.0f, 1.0f), "drawcolor", "this"))
    , d_activated(initData(&d_activated, true, "activated", "If true, draw image on screen"))
    {
        m_dirty = true;

        c_image.addInput(&d_image);
        c_image.addCallback([=] () { m_dirty = true; });

        m_textureImage = TEXTURE_UNASSIGNED;
    }

    virtual ~BaseOpenCVViewer()
    {
        if (m_textureImage != TEXTURE_UNASSIGNED) glDeleteTextures(1, &m_textureImage);
        m_textureImage = TEXTURE_UNASSIGNED;
    }

    virtual Corners getCorners() = 0;

    void computeBBox(flow::gl::BoundingBox * bbox) {
        auto corners = getCorners();

        const Vector3 & C = corners.getOrigin();
        const Vector3 & X = corners.getX();
        const Vector3 & Y = corners.getY();

        bbox->include(C);
        bbox->include(C+X);
        bbox->include(C+X+Y);
        bbox->include(C+Y);
    }

    void draw(const flow::gl::VisualParams * /*flag*/) override {
        if (!d_activated.getValue()) return;
        if (d_drawcolor.getValue()[3] == 0.0) return;

        if (m_dirty) {
            updateTexture(d_image.getValue());
            m_dirty = false;
        }

        auto corners = getCorners();

        const Vector3 & C = corners.getOrigin();
        const Vector3 & X = corners.getX();
        const Vector3 & Y = corners.getY();

        drawImpl(C,C+X,C+X+Y,C+Y);
    }

    void updateTexture(const cv::Mat& img)
    {
        if (img.rows == 0 || img.cols == 0) return;

        if (m_textureImage == TEXTURE_UNASSIGNED) glGenTextures(1, &m_textureImage);

        glBindTexture(GL_TEXTURE_2D, m_textureImage);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        // Set texture clamping method
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP);

        // use fast 4-byte alignment (default anyway) if possible
        glPixelStorei(GL_UNPACK_ALIGNMENT, (img.step & 3) ? 1 : 4);

        // set length of one complete row in data (doesn't need to equal image.cols)
        glPixelStorei(GL_UNPACK_ROW_LENGTH, (GLint)(img.step / img.elemSize()));

        if (img.channels() == 1)
        {
            glTexImage2D(GL_TEXTURE_2D,       // Type of texture
                         0,                   // Pyramid level (for mip-mapping) - 0 is the top level
                         GL_LUMINANCE,        // Internal colour format to convert to
                         img.cols,            // Image width  i.e. 640 for Kinect in standard mode
                         img.rows,            // Image height i.e. 480 for Kinect in standard mode
                         0,                   // Border width in pixels (can either be 1 or 0)
                         GL_LUMINANCE,        // Input image format (i.e. GL_RGB, GL_RGBA, GL_BGR etc.)
                         GL_UNSIGNED_BYTE,    // Image data type
                         img.clone().ptr());  // The actual image data itself
        }
        else if (img.channels() == 3)
        {
            glTexImage2D(GL_TEXTURE_2D,     // Type of texture
                         0,                 // Pyramid level (for mip-mapping) - 0 is the top level
                         GL_RGB,            // Internal colour format to convert to
                         img.cols,          // Image width  i.e. 640 for Kinect in standard mode
                         img.rows,          // Image height i.e. 480 for Kinect in standard mode
                         0,                 // Border width in pixels (can either be 1 or 0)
                         GL_BGR,            // Input image format (i.e. GL_RGB, GL_RGBA, GL_BGR etc.)
                         GL_UNSIGNED_BYTE,  // Image data type
                         img.ptr());        // The actual image data itself
        }
        else if (img.channels() == 4)
        {
            glTexImage2D(GL_TEXTURE_2D,     // Type of texture
                         0,                 // Pyramid level (for mip-mapping) - 0 is the top level
                         GL_RGBA,           // Internal colour format to convert to
                         img.cols,          // Image width  i.e. 640 for Kinect in standard mode
                         img.rows,          // Image height i.e. 480 for Kinect in standard mode
                         0,                 // Border width in pixels (can either be 1 or 0)
                         GL_BGRA,           // Input image format (i.e. GL_RGB, GL_RGBA, GL_BGR etc.)
                         GL_UNSIGNED_BYTE,  // Image data type
                         img.ptr());        // The actual image data itself
        }

        glGenerateMipmap(GL_TEXTURE_2D);

        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
        glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);
    }

    void drawImpl(const Vector3& p1, const Vector3& p2, const Vector3& p3, const Vector3& p4) {
        glDisable(GL_LIGHTING);

        glColor4f(1, 1, 1, 1);

        if (m_textureImage != TEXTURE_UNASSIGNED) {
            glEnable(GL_BLEND);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
            glEnable(GL_TEXTURE_2D);
            glBindTexture(GL_TEXTURE_2D, m_textureImage);
            glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
        }

        glColor4f(d_drawcolor.getValue()[0], d_drawcolor.getValue()[1], d_drawcolor.getValue()[2], d_drawcolor.getValue()[3]);

        glBegin(GL_QUADS);
        glTexCoord2f(0, 0);
        glVertex3dv(p1.data());
        glTexCoord2f(0, 1);
        glVertex3dv(p2.data());
        glTexCoord2f(1, 1);
        glVertex3dv(p3.data());
        glTexCoord2f(1, 0);
        glVertex3dv(p4.data());
        glEnd();

        glDisable(GL_TEXTURE_2D);
        glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    }

protected:
    unsigned m_textureImage;
    bool m_dirty;
};

}
