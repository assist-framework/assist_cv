#pragma once
#include <assist/image/data/ImageData.h>
#include <assist/opencv/data/BaseOpenCVData.h>

#include <assist/core/model/TaskNode.h>
#include "assist/opencv/task/BaseOpenCVStreamer.h"
#include <assist/gl/visual/VisualModel.h>
#include <GL/glew.h>
#include <GL/gl.h>

#define TEXTURE_UNASSIGNED ((unsigned)-1)

namespace assist::opencv {

class TextureRendering : public core::TaskNode, public assist::gl::BaseVisualModel {
public:

    core::DataLinkIn<OpenCVImageData> d_inputImage;
    core::DataLinkIn<CornersData> d_corners;
    Params<Vector4> d_drawcolor;
    Params<bool> d_activated;

    TextureRendering()
    : d_inputImage(initLink(&d_inputImage, "inputImage", "inputImage"))
    , d_corners(initLink(&d_corners,"corners", "Image position corners"))
    , d_drawcolor(core::TaskNode::initParams(&d_drawcolor, Vector4(1.0f, 1.0f, 1.0f, 1.0f), "drawcolor", "this"))
    , d_activated(core::TaskNode::initParams(&d_activated, true, "activated", "If true, draw image on screen"))
    {
        installTask(std::bind(&TextureRendering::execute,this))
                .addRequirements<core::TaskRequirement_Connected>({&d_inputImage})
                .addInputs<core::TaskInput_OnEvent<core::TaskEvent_Modification> >({&d_inputImage})
                .addInputs<core::TaskInput_OnTaskValidation >();

        m_dirty = true;
        m_textureImage = TEXTURE_UNASSIGNED;
    }

    virtual ~TextureRendering() {
        if (m_textureImage != TEXTURE_UNASSIGNED) glDeleteTextures(1, &m_textureImage);
        m_textureImage = TEXTURE_UNASSIGNED;
    }

    void execute() {
        m_dirty = true;
    }

    virtual void draw(assist::gl::BaseCamera * ) {
        if (!d_activated.getValue()) return;
        if (!d_inputImage.isConnectedToData()) return;
        if (!d_corners.isConnectedToData()) return;

        const Vector3 & C = d_corners.getValue().getOrigin();
        const Vector3 & X = d_corners.getValue().getX();
        const Vector3 & Y = d_corners.getValue().getY();

        Vector3 p1 = C;
        Vector3 p2 = C + Y;
        Vector3 p3 = C + X + Y;
        Vector3 p4 = C + X;

        glDisable(GL_LIGHTING);

        glColor4f(1, 1, 1, 1);

        if (m_dirty)
        {
            updateTexture(d_inputImage.getValue().asCVMat());
            m_dirty = false;
        }

        if (m_textureImage != TEXTURE_UNASSIGNED)
        {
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

    void computeBBox(assist::gl::BoundingBox & bbox) override {
        if (!d_activated.getValue()) return;
        const Vector3 & C = d_corners.getValue().getOrigin();
        const Vector3 & X = d_corners.getValue().getX();
        const Vector3 & Y = d_corners.getValue().getY();

        bbox.include(C);
        bbox.include(C+X);
        bbox.include(C+X+Y);
        bbox.include(C+Y);
        bbox.include(C+cross(X,Y)*0.1);
    }

    void updateTexture(const cv::Mat& img) {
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

protected:
    unsigned m_textureImage;
    bool m_dirty;
};

}
