#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/type/Vec.h>
#include <assist/core/model/TaskNode.h>
#include <assist/image/data/ImageData.h>
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_internal.h>
#include <assist/visual/Utils.h>
#include <assist/visual/window/ImguiWindow.h>
#include <assist/visual/custom_gui/BaseCustomGUI.h>
#include <list>
#include <assist/core/model/TaskPolicy.h>
#include <assist/visual/window/MainWindow.h>
#include <assist/image/data/ProjectionTypes.h>
#include <assist/gl/camera/BaseCamera.h>
#include <assist/gl/GLContext.h>
#include <assist/visual/widget/WidgetData.h>
#include <assist/gl/visual/DrawTool.h>
#include <assist/opencv/data/OpenCVImageData.h>
#include <opencv2/core/eigen.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>
#include <opencv2/calib3d/calib3d.hpp>
#include <opencv2/core/core.hpp>
#include <opencv2/imgproc/imgproc.hpp>
#include <vector>

namespace assist::opencv {

class PnPCalibrationGui : public visual::BaseCustomGUI {
public:

    typedef enum { VIEW, INTRINSIC, EXTRINSIC} TAB_SELECTED;

    PnPCalibrationGui()
    : m_intrinsicData(NULL)
    , m_3d_pos(NULL)
    , m_projection_matrix(NULL)

    {
        m_textureImage = 0;
        m_image_width = 0;
        m_image_height = 0;
        m_image_channel = 0;
        m_image_nmodifs = 0;

        m_frameDepth= 0;
        m_frameTexture = 0;
        m_frameBuff = 0;

        m_miniFrameTexture = 0;
        m_miniFrameBuff = 0;
        m_miniFrameDepth = 0;

        m_mini_viewportSize = ImVec2(0,0);
        m_viewportSize = ImVec2(0,0);

        m_menu_panel_width = 200;
        m_menu_panel_height = 600;

        m_znear = 0.0;
        m_zfar = 1000.0;

        m_radius = 0.1;

        m_binding_click = -1;

        m_depth = 50;

        m_mini_cam_dist = 1.0;

        m_select_intrisic_calib = -1;

        m_chess_board_size = cv::Size(7,6);

        m_search_intrinsic = false;

        m_intrisic_reprojection_error = -1;
    }

    virtual ~PnPCalibrationGui()	{
        if (m_imageTexture) glDeleteTextures(1,&m_imageTexture);
        if (m_frameDepth) glDeleteTextures(1,&m_frameDepth);
        if (m_frameBuff) glDeleteFramebuffers(1,&m_frameBuff);

        if (m_miniFrameTexture) glDeleteTextures(1,&m_miniFrameTexture);
        if (m_miniFrameDepth) glDeleteTextures(1,&m_miniFrameDepth);
        if (m_miniFrameBuff) glDeleteFramebuffers(1,&m_miniFrameBuff);

        if (m_textureImage) glDeleteTextures(1,&m_textureImage);

        for (unsigned i=0;i<m_image_calib_texid.size();i++)
            glDeleteTextures(1,m_image_calib_texid.data()+i);

        m_textureImage = 0;

        m_frameTexture = 0;
        m_frameBuff = 0;

        m_miniFrameTexture = 0;
        m_miniFrameBuff = 0;

    }

    const char* GetGlExtensionsList()
    {
        return reinterpret_cast<const char*>(glGetString(GL_EXTENSIONS));
    }


    bool CanUseGlExtension(const std::string& ext)
    {
        const char * extensions = GetGlExtensionsList();
        if( extensions && std::string(extensions).find( ext ) != std::string::npos )
            return true;
        return false;
    }

    void initVisual(const ImVec2 & screenSize,GLuint & fb,GLuint & ft,GLuint & fd,ImVec2 & vp) {
        if (ft) glDeleteTextures(1,&ft);
        if (fd) glDeleteTextures(1,&fd);
        if (fb) glDeleteFramebuffers(1,&fb);

        glGenFramebuffers(1, &fb);
        glBindFramebuffer(GL_FRAMEBUFFER, fb);

        glGenTextures(1, &ft);
        glBindTexture(GL_TEXTURE_2D, ft);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA ,  screenSize.x, screenSize.y, 0, GL_RGBA, GL_UNSIGNED_BYTE, NULL);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, ft, 0);

        // Set the list of draw buffers.
        GLenum DrawBuffers[1] = {GL_COLOR_ATTACHMENT0};
        glDrawBuffers(1, DrawBuffers); // "1" is the size of DrawBuffers

        glGenTextures(1, &fd);
        glBindTexture(GL_TEXTURE_2D, fd);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT24, screenSize.x, screenSize.y, 0, GL_DEPTH_COMPONENT, GL_UNSIGNED_BYTE, NULL);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, fd, 0);

        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        vp = screenSize;

//        std::cout << "INIT VISUAL vb = " << fb << " ft = " << ft << " fd = " << fd << std::endl;
    }

    void compute_camera_opengl() {
        image::ProjectionMatrixData & P = m_projection_matrix->beginEdit();
        P = image::ProjectionMatrixData(m_intrinsicData->getValue(),m_extrinsic->getValue());


        m_bbox.clear();
        for (unsigned i=0;i<m_3d_pos->getValue().size();i++) {
            m_bbox.include(m_3d_pos->getValue()[i]);
        }

        auto & camera = m_extrinsic->getValue();

        Matrix3 ori;
        camera.getOrientation().toMatrix(ori);

        P.build_opengl_projection_matrix(m_intrinsicData->getValue().getCameraMatrix(),m_projmatrix.ptr(),m_viewportSize.x,m_viewportSize.y,m_znear,m_zfar);
        P.build_opengl_modelview_matrix(camera.getCenter(),ori,m_viewmatrix.ptr());

//        std::cout << m_viewmatrix << std::endl;

        Vector3 C = P.get3DFrom2DPosition(0,0,m_depth);
        Vector3 X = P.get3DFrom2DPosition(m_viewportSize.x,0,m_depth) - C;
        Vector3 Y = P.get3DFrom2DPosition(0,m_viewportSize.y,m_depth) - C;

        m_c0 = C;
        m_c1 = C + Y;
        m_c2 = C + X + Y;
        m_c3 = C + X;


        m_projection_matrix->endEdit();
    }

    bool isDirty() {
        const auto & image = m_image->getValue();
        return m_textureImage == 0 ||
               m_image->getNumberOfModification() != m_image_nmodifs ||
               image.width() != m_image_width ||
               image.height() != m_image_height ||
               image.channels() != m_image_channel;
    }

    void updateTexture() {
        if (m_image == NULL) return;

        const auto & image = m_image->getValue();
        m_image_nmodifs = m_image->getNumberOfModification();

        if (m_image_width != image.width() ||
            m_image_height != image.height() ||
            m_image_channel != image.channels()) {

            if (m_textureImage) {
                glDeleteTextures(1, &m_textureImage);
                m_textureImage = 0;
            }
        }

        m_image_width = image.width();
        m_image_height = image.height();
        m_image_channel = image.channels();
        if (m_image_width == 0 || m_image_height == 0 || m_image_channel == 0) return;


        if (m_textureImage == 0) glGenTextures(1, &m_textureImage);

        glBindTexture(GL_TEXTURE_2D, m_textureImage);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        // Set texture clamping method
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP);

        // use fast 4-byte alignment (default anyway) if possible
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

        // set length of one complete row in data (doesn't need to equal image.cols)
//        glPixelStorei(GL_UNPACK_ROW_LENGTH, (GLint)(img.step / img.elemSize()));

        if (image.channels() == 1)
        {
            glTexImage2D(GL_TEXTURE_2D,       // Type of texture
                         0,                   // Pyramid level (for mip-mapping) - 0 is the top level
                         GL_LUMINANCE,        // Internal colour format to convert to
                         image.width(),            // Image width  i.e. 640 for Kinect in standard mode
                         image.height(),            // Image height i.e. 480 for Kinect in standard mode
                         0,                   // Border width in pixels (can either be 1 or 0)
                         GL_LUMINANCE,        // Input image format (i.e. GL_RGB, GL_RGBA, GL_BGR etc.)
                         GL_UNSIGNED_BYTE,    // Image data type
                         image.data());  // The actual image data itself
        }
        else if (image.channels() == 3)
        {
            glTexImage2D(GL_TEXTURE_2D,     // Type of texture
                         0,                 // Pyramid level (for mip-mapping) - 0 is the top level
                         GL_RGB,            // Internal colour format to convert to
                         image.width(),          // Image width  i.e. 640 for Kinect in standard mode
                         image.height(),          // Image height i.e. 480 for Kinect in standard mode
                         0,                 // Border width in pixels (can either be 1 or 0)
                         GL_RGB,            // Input image format (i.e. GL_RGB, GL_RGBA, GL_BGR etc.)
                         GL_UNSIGNED_BYTE,  // Image data type
                         image.data());        // The actual image data itself
        }
        else if (image.channels() == 4)
        {
            glTexImage2D(GL_TEXTURE_2D,     // Type of texture
                         0,                 // Pyramid level (for mip-mapping) - 0 is the top level
                         GL_RGBA,           // Internal colour format to convert to
                         image.width(),          // Image width  i.e. 640 for Kinect in standard mode
                         image.height(),          // Image height i.e. 480 for Kinect in standard mode
                         0,                 // Border width in pixels (can either be 1 or 0)
                         GL_RGBA,           // Input image format (i.e. GL_RGB, GL_RGBA, GL_BGR etc.)
                         GL_UNSIGNED_BYTE,  // Image data type
                         image.data());        // The actual image data itself
        }

        glGenerateMipmap(GL_TEXTURE_2D);

//        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
        glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);
    }

    void doDrawMiniGl(const ImVec2 & screenSize) {
        if (m_extrinsic ==NULL) return;
        if (m_image == NULL) return;
        if (m_3d_pos == NULL) return;

//        ImVec2 screenSize = ImGui::GetContentRegionAvail();

        if (m_mini_viewportSize.x != screenSize.x || m_mini_viewportSize.y != screenSize.y) {
            initVisual(screenSize,m_miniFrameBuff,m_miniFrameTexture,m_miniFrameDepth,m_mini_viewportSize);
        }

        glBindFramebuffer(GL_FRAMEBUFFER, m_miniFrameBuff);
//        glBindTexture(GL_TEXTURE_2D, m_miniFrameTexture);
//        glBindTexture(GL_TEXTURE_2D, m_miniDepthTexture);

        glViewport(0, 0, m_mini_viewportSize.x,m_mini_viewportSize.y);

        // Poor filtering. Needed !
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);

        glClearColor(0,0,0,1);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glClearDepth(1.0);

        glMatrixMode(GL_PROJECTION);  // Select The Projection Matrix
        glLoadIdentity();                // Reset The Projection Matrix
        glMatrixMode(GL_MODELVIEW);  // Select The Model View Matrix
        glLoadIdentity();

        gluPerspective(40.0,
                       (GLdouble) screenSize.x / (GLdouble) screenSize.y,
                       0.001 * m_bbox.norm(),
                       100.0 * m_bbox.norm());


//        const Quat & ori = m_mini_cam_orientation;
//        const Vector3 & pos = m_mini_cam_position;

//        Vector3 Y = ori.rotate(Vector3(0, 1, 0));
//        Vector3 Z = ori.rotate(Vector3(0, 0, -1));

//        Vector3 camera_lookAt;//


        Quat ori = Quat::fromEuler(m_mini_cam_euler[0],m_mini_cam_euler[1],m_mini_cam_euler[2]);

        Vec3d Y = ori.rotate(Vec3d(0,1,0));
        Vec3d z = ori.rotate(Vec3d(0,0,1));

        Vec3d camera_lookAt = m_extrinsic->getValue().getCenter();
        Vec3d pos = camera_lookAt - z * m_mini_cam_dist;

        gluLookAt(pos[0], pos[1], pos[2],
                  camera_lookAt[0], camera_lookAt[1], camera_lookAt[2],
                  Y[0], Y[1], Y[2]);

        glDisable(GL_LIGHTING);
        glEnable(GL_DEPTH_TEST);


        Vec3d Pcam = m_extrinsic->getValue().getCenter();
        Quat Rcam = m_extrinsic->getValue().getOrientation();
        Vec4f color(1,1,1,1);
        assist::gl::DrawTool draw_tool;
        draw_tool.drawLine(Pcam,m_c0,color);
        draw_tool.drawLine(Pcam,m_c1,color);
        draw_tool.drawLine(Pcam,m_c2,color);
        draw_tool.drawLine(Pcam,m_c3,color);

        double size = m_bbox.norm()*0.5;
        glLineWidth(5.0);
        draw_tool.drawLine(Pcam,Pcam+Rcam.rotate(Vec3d(1,0,0))*size,Vec4f(1,0,0,1));
        draw_tool.drawLine(Pcam,Pcam+Rcam.rotate(Vec3d(0,1,0))*size,Vec4f(0,1,0,1));
        draw_tool.drawLine(Pcam,Pcam+Rcam.rotate(Vec3d(0,0,1))*size,Vec4f(0,0,1,1));
        glLineWidth(1.0);


        drawImage();
        drawPointCloud();

        glFlush();

//        glBindTexture(GL_TEXTURE_2D, 0);
        glBindFramebuffer(GL_FRAMEBUFFER, 0);


        ImTextureID id = (ImTextureID) ((long)m_miniFrameTexture); // first cast as long to avoid warning
        ImGui::Image(id, screenSize, ImVec2(0, 1), ImVec2(1, 0)); //Draw opengl texture

        ImGui::SetCursorPosY(0);
        ImGui::Text("Dist : %f Euler : %f %f %f",m_mini_cam_dist, m_mini_cam_euler[0], m_mini_cam_euler[1], m_mini_cam_euler[2]);
    }

    void drawIntrisic(const ImVec2 & screenSize) {
        if (m_select_intrisic_calib==-1) return;

        if (m_3d_pos == NULL || m_intrinsicData == NULL || m_image==NULL || m_projection_matrix==NULL) {
            ImGui::Text("You Must select all components for calibration/rendering");
            return;
        }

//        ImVec2 screenSize = ImGui::GetWindowSize();

        if (m_viewportSize.x != screenSize.x || m_viewportSize.y != screenSize.y) {
            initVisual(screenSize,m_frameBuff,m_frameTexture,m_frameDepth,m_viewportSize);
        }

        glBindFramebuffer(GL_FRAMEBUFFER, m_frameBuff);
//        glBindTexture(GL_TEXTURE_2D, m_frameTexture);

        glViewport(0, 0, m_viewportSize.x,m_viewportSize.y);

        // Poor filtering. Needed !
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);

        glDisable(GL_LIGHTING);
        glDisable(GL_DEPTH_TEST);

        glClearColor(0,0,0,1);
        glClearDepth(1.0);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glMatrixMode(GL_MODELVIEW);  // Select The Projection Matrix
        glLoadIdentity();
        glMatrixMode(GL_PROJECTION);  // Select The Projection Matrix
        glLoadIdentity();
        glOrtho( 0,screenSize.x,screenSize.y,0,0.0f,100.0f);


        GLuint tex = m_image_calib_texid[m_select_intrisic_calib];

        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, tex);
        glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);

        glColor3f(1,1,1);

        glBegin(GL_QUADS);
            glTexCoord2f(0, 0);glVertex2f(0,0);
            glTexCoord2f(0, 1);glVertex2f(0,screenSize.y);
            glTexCoord2f(1, 1);glVertex2f(screenSize.x,screenSize.y);
            glTexCoord2f(1, 0);glVertex2f(screenSize.x,0);
        glEnd();
        glDisable(GL_TEXTURE_2D);


        glLineWidth(2.0);
        auto & vec = m_image_calib_points[m_select_intrisic_calib];
        auto & image_size = m_image_calib_image_size[m_select_intrisic_calib];

        for (unsigned i=0;i<vec.size();i++) {
            const cv::Point2f & p = vec[i];

            double r = (double) i/(double) vec.size();
            double b = 1.0 - r;

            glColor4f(r,0,b,1);
            glBegin(GL_LINES);
                glVertex2f(screenSize.x*(p.x-5)/image_size.width,
                           screenSize.y*(p.y-5)/image_size.height);

                glVertex2f(screenSize.x*(p.x+5)/image_size.width,
                           screenSize.y*(p.y+5)/image_size.height);

                glVertex2f(screenSize.x*(p.x-5)/image_size.width,
                           screenSize.y*(p.y+5)/image_size.height);

                glVertex2f(screenSize.x*(p.x+5)/image_size.width,
                           screenSize.y*(p.y-5)/image_size.height);
            glEnd();
        }

        glFlush();

//        glBindTexture(GL_TEXTURE_2D, 0);
        glBindFramebuffer(GL_FRAMEBUFFER, 0);


        ImTextureID id = (ImTextureID) ((long)m_frameTexture); // first cast as long to avoid warning
        ImGui::Image(id, screenSize, ImVec2(0, 1), ImVec2(1, 0)); //Draw opengl texture
    }

    void take_picture(const cv::Size & patternSize, const cv::Mat & gray,const cv::vector<cv::Point2f> & points) {
       m_select_intrisic_calib = m_image_calib_texid.size();
       m_image_calib_pattern_size.push_back(patternSize);
       m_image_calib_image_size.push_back(cv::Size(gray.cols,gray.rows));

       GLuint newtex;
       glGenTextures(1, &newtex);
       m_image_calib_texid.push_back(newtex);
       m_image_calib_points.push_back(points);


       glBindTexture(GL_TEXTURE_2D, newtex);

       glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
       glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

       // Set texture clamping method
       glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP);
       glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP);

       // use fast 4-byte alignment (default anyway) if possible
       glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

       glTexImage2D(GL_TEXTURE_2D,       // Type of texture
                    0,                   // Pyramid level (for mip-mapping) - 0 is the top level
                    GL_LUMINANCE,        // Internal colour format to convert to
                    gray.cols,            // Image width  i.e. 640 for Kinect in standard mode
                    gray.rows,            // Image height i.e. 480 for Kinect in standard mode
                    0,                   // Border width in pixels (can either be 1 or 0)
                    GL_LUMINANCE,        // Input image format (i.e. GL_RGB, GL_RGBA, GL_BGR etc.)
                    GL_UNSIGNED_BYTE,    // Image data type
                    gray.data);  // The actual image data itself

       glGenerateMipmap(GL_TEXTURE_2D);
       glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);
    }

    void drawMiniIntrisic(const ImVec2 & screenSize) {
        if (m_image == NULL) return;
        if (m_image->getValue().asCVMat().cols == 0 || m_image->getValue().asCVMat().rows == 0) return;

        if (m_mini_viewportSize.x != screenSize.x || m_mini_viewportSize.y != screenSize.y) {
            initVisual(screenSize,m_miniFrameBuff,m_miniFrameTexture,m_miniFrameDepth,m_mini_viewportSize);
        }

        glBindFramebuffer(GL_FRAMEBUFFER, m_miniFrameBuff);
//        glBindTexture(GL_TEXTURE_2D, m_frameTexture);

        glViewport(0, 0, m_mini_viewportSize.x,m_mini_viewportSize.y);

        // Poor filtering. Needed !
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);

        glDisable(GL_LIGHTING);
        glDisable(GL_DEPTH_TEST);

        glClearColor(0,0,0,1);
        glClearDepth(1.0);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glMatrixMode(GL_MODELVIEW);  // Select The Projection Matrix
        glLoadIdentity();
        glMatrixMode(GL_PROJECTION);  // Select The Projection Matrix
        glLoadIdentity();
        glOrtho( 0,screenSize.x,screenSize.y,0,0.0f,100.0f);

        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, m_textureImage);
        glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);

        glColor3f(1,1,1);

        glBegin(GL_QUADS);
            glTexCoord2f(0, 0);glVertex2f(0,0);
            glTexCoord2f(0, 1);glVertex2f(0,screenSize.y);
            glTexCoord2f(1, 1);glVertex2f(screenSize.x,screenSize.y);
            glTexCoord2f(1, 0);glVertex2f(screenSize.x,0);
        glEnd();
        glDisable(GL_TEXTURE_2D);

        glFlush();

//        glBindTexture(GL_TEXTURE_2D, 0);
        glBindFramebuffer(GL_FRAMEBUFFER, 0);


        ImTextureID id = (ImTextureID) ((long)m_miniFrameTexture); // first cast as long to avoid warning
        ImGui::Image(id, screenSize, ImVec2(0, 1), ImVec2(1, 0)); //Draw opengl texture
    }

    void doDraw3D(const ImVec2 & screenSize) {
        if (m_3d_pos == NULL || m_intrinsicData == NULL || m_image==NULL || m_projection_matrix==NULL) {
            ImGui::Text("You Must select all components for calibration/rendering");
            return;
        }

//        ImVec2 screenSize = ImGui::GetWindowSize();

        if (m_viewportSize.x != screenSize.x || m_viewportSize.y != screenSize.y) {
            initVisual(screenSize,m_frameBuff,m_frameTexture,m_frameDepth,m_viewportSize);
        }

        glBindFramebuffer(GL_FRAMEBUFFER, m_frameBuff);
//        glBindTexture(GL_TEXTURE_2D, m_frameTexture);

        glViewport(0, 0, m_viewportSize.x,m_viewportSize.y);

        // Poor filtering. Needed !
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);

        glDisable(GL_LIGHTING);
        glDisable(GL_DEPTH_TEST);

        glClearColor(0,0,0,1);
        glClearDepth(1.0);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        compute_camera_opengl();

        glMatrixMode(GL_PROJECTION);  // Select The Projection Matrix
        glLoadIdentity();                // Reset The Projection Matrix
        glMultMatrixd(m_projmatrix.ptr());

        glMatrixMode(GL_MODELVIEW);  // Select The Model View Matrix
        glLoadIdentity();               // Reset The Model View Matrix
        glMultMatrixd(m_viewmatrix.ptr());

        drawImage();

        drawPointCloud();


        if (m_show_2d && m_2d_pos!=NULL) {
//            glDisable(GL_DEPTH_TEST);
            glMatrixMode(GL_MODELVIEW);  // Select The Projection Matrix
            glLoadIdentity();
            glMatrixMode(GL_PROJECTION);  // Select The Projection Matrix
            glLoadIdentity();
//            float aspect = screenSize.x / screenSize.y;
            glOrtho( 0,screenSize.x,screenSize.y,0,0.0f,100.0f);
//            glOrtho(-50.0 * aspect, 50.0 * aspect, -50.0, 50.0, 1.0, -1.0);

            glLineWidth(2.0);
            glColor4f(0,0,1,1);

            auto & select_2d = m_2d_pos->getValue();

            for (unsigned i=0;i<select_2d.size();i++) {
                if (! m_select_calib[i]) continue;

                glBegin(GL_LINES);
                    glVertex2f(screenSize.x*(select_2d[i][0]-5)/m_image_width,
                               screenSize.y*(select_2d[i][1]-5)/m_image_height);

                    glVertex2f(screenSize.x*(select_2d[i][0]+5)/m_image_width,
                               screenSize.y*(select_2d[i][1]+5)/m_image_height);

                    glVertex2f(screenSize.x*(select_2d[i][0]-5)/m_image_width,
                               screenSize.y*(select_2d[i][1]+5)/m_image_height);

                    glVertex2f(screenSize.x*(select_2d[i][0]+5)/m_image_width,
                               screenSize.y*(select_2d[i][1]-5)/m_image_height);
                glEnd();
            }
        }

        glFlush();

//        glBindTexture(GL_TEXTURE_2D, 0);
        glBindFramebuffer(GL_FRAMEBUFFER, 0);


        ImTextureID id = (ImTextureID) ((long)m_frameTexture); // first cast as long to avoid warning
        ImGui::Image(id, screenSize, ImVec2(0, 1), ImVec2(1, 0)); //Draw opengl texture
    }

    void drawPointCloud() {
        auto & point_cloud = m_3d_pos->getValue();

        gl::DrawTool draw_tool;
        for (unsigned i = 0; i < point_cloud.size(); i++){
            if ((int) i == m_binding_click)
                draw_tool.drawSphere(point_cloud[i], m_radius, Vec4f(0,1,0,1));
            else
                draw_tool.drawSphere(point_cloud[i], m_radius, Vec4f(1,0,0,1));
        }
    }

    void drawImage() {

        if (m_textureImage)
        {
            glEnable(GL_BLEND);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
            glEnable(GL_TEXTURE_2D);
            glBindTexture(GL_TEXTURE_2D, m_textureImage);
            glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
        }

        glColor3f(1,1,1);

        glBegin(GL_QUADS);
        glTexCoord2f(0, 0);
        glVertex3dv(m_c0.data());
        glTexCoord2f(0, 1);
        glVertex3dv(m_c1.data());
        glTexCoord2f(1, 1);
        glVertex3dv(m_c2.data());
        glTexCoord2f(1, 0);
        glVertex3dv(m_c3.data());
        glEnd();

        glDisable(GL_TEXTURE_2D);

    }

    template<class TYPE>
    void ShowSelection(const char * title, typename TYPE::SPtr & selection) {
        std::vector<std::string> names;
        std::vector<typename TYPE::SPtr> objects;

        names.push_back("Create");
        objects.push_back(NULL);

        unsigned selected = std::numeric_limits<unsigned>::max();
        for (auto it=core::Context::getRootContext()->getNodes().cbegin();it!=core::Context::getRootContext()->getNodes().cend();it++) {
            if (auto d = std::dynamic_pointer_cast<TYPE>(it->second)) {
                if (d.get() == selection.get()) selected = objects.size();
                names.push_back(d->getName());
                objects.push_back(d);
            }
        }

//        if (names.size() == 1) {
//            std::string error("You must create a ");
//            error += core::helper::NameDecoder::decodeFullName(typeid(TYPE));
//            ImGui::Text("%s", error.c_str());
//            return;
//        } else
        if (objects.size() == 2) {
            selection = objects[1];
        }

        ImGui::PushItemWidth(ImGui::CalcTextSize("Minimum-size").x * 1.5);
        if(visual::comboSelection(names,selected,title)) {
            if (selected == 0) {
                typename TYPE::SPtr obj(new TYPE());
                obj->setName(core::helper::NameDecoder::decodeFullName(typeid(TYPE)));
                core::Context::getRootContext()->addNode(obj);
                selection = obj;
            } else if (selected<objects.size()) {
                selection = objects[selected];
            }
        }
        ImGui::PopItemWidth();

        if (selection==NULL) return;
        auto w = selection->internalData().template get<visual::BaseWidgetData>();
        if (w==NULL) {
            w = visual::WidgetFactory::getFactory()->create(selection);
            if (w) selection->internalData().template set<visual::BaseWidgetData>(w);
        }


        if (w) {
            ImGui::PushID(w.get());
            w->draw_widget(ImGui::GetContentRegionAvail().x,200);
            ImGui::PopID();
        }
    }

    void drawViewSelection() {
        double height = 0;
        ImGui::BeginChild("##intrinsic",ImVec2(0,height),ImGuiChildFlags_AutoResizeY|ImGuiChildFlags_Border|ImGuiChildFlags_FrameStyle);
//        ImGui::Text("Intrinsic Data:");
        ShowSelection<core::DataNode<image::IntrinsicMatrixData> >("Intrinsic Matrix",m_intrinsicData);
        ImGui::EndChild();

        ImGui::Spacing();
        ImGui::Separator();
        ImGui::Spacing();

        ImGui::BeginChild("##extrinsic",ImVec2(0,height),ImGuiChildFlags_AutoResizeY|ImGuiChildFlags_Border|ImGuiChildFlags_FrameStyle);
//        ImGui::Text("Extrinsic Data:");
        ShowSelection<core::DataNode<Rigid3d> >("Extrinsic Matrix",m_extrinsic);
        ImGui::EndChild();

        ImGui::Spacing();
        ImGui::Separator();
        ImGui::Spacing();

        ImGui::BeginChild("##3dposition",ImVec2(0,height),ImGuiChildFlags_AutoResizeY|ImGuiChildFlags_Border|ImGuiChildFlags_FrameStyle);
//        ImGui::Text("3D position:");
        ShowSelection<core::DataNode<std::vector<Vec3d> > >("3D Position",m_3d_pos);
        ImGui::EndChild();

        ImGui::Spacing();
        ImGui::Separator();
        ImGui::Spacing();

        ImGui::BeginChild("##2dposition",ImVec2(0,height),ImGuiChildFlags_AutoResizeY|ImGuiChildFlags_Border|ImGuiChildFlags_FrameStyle);
//        ImGui::Text("2D position:");
        ShowSelection<core::DataNode<std::vector<Vec2d> > >("2D Position",m_2d_pos);
        ImGui::EndChild();

        ImGui::Spacing();
        ImGui::Separator();
        ImGui::Spacing();

        ImGui::BeginChild("##projection",ImVec2(0,height),ImGuiChildFlags_AutoResizeY|ImGuiChildFlags_Border|ImGuiChildFlags_FrameStyle);
//        ImGui::Text("ProjectionMatrix:");
        ShowSelection<core::DataNode<image::ProjectionMatrixData > >("ProjectionMatrix",m_projection_matrix);
        ImGui::EndChild();

        ImGui::Spacing();
        ImGui::Separator();
        ImGui::Spacing();

        ImGui::BeginChild("##image",ImVec2(0,height),ImGuiChildFlags_AutoResizeY|ImGuiChildFlags_Border|ImGuiChildFlags_FrameStyle);
//        ImGui::Text("Image:");
        ShowSelection<core::DataNode<opencv::OpenCVImageData> >("Image",m_image);
        ImGui::EndChild();
//        ImGui::Separator();
    }

    void drawMenuView() {


        ImGui::InputDouble("zNear",&m_znear);
        ImGui::InputDouble("zFar",&m_zfar);
        ImGui::InputDouble("radius",&m_radius);
        ImGui::InputDouble("depth",&m_depth);
        ImGui::Text("Resolution : %d %d",m_image_width,m_image_height);
    }

    void doCalibrationPnP() {
        cv::vector<cv::Point3f> pos3d;
        cv::vector<cv::Point2f> pos2d;

        auto & select_2d = m_2d_pos->getValue();

        for (unsigned i=0;i<m_select_calib.size();i++) {
            if (m_select_calib[i]) {
                cv::Point3f outputPos3d(m_3d_pos->getValue()[i][0], m_3d_pos->getValue()[i][1], m_3d_pos->getValue()[i][2]);
                pos3d.push_back(outputPos3d);

                cv::Point2f outputPos2d(select_2d[i][0], select_2d[i][1]);
                pos2d.push_back(outputPos2d);
            }
        }

        if (pos3d.empty()) return;
        if (pos2d.empty()) return;

        if (pos3d.size() != pos2d.size() || pos2d.size() < 6)
        {
            std::cerr << "Cannot calibrate with different size of 2D/3D points" << std::endl;
            return;
        }

        calibrationOpenCVPNP(pos3d, pos2d);
    }

    void calibrationOpenCVPNP(const cv::vector<cv::Point3f>& pos3d, const cv::vector<cv::Point2f>& pos2d) {
//        if (m_intrinsicData->getValue().getX0() == 0 || m_intrinsicData->getValue().getY0() == 0) return;

        // model matrix based on img size
        cv::Mat cvCameraMatrix(3, 3, CV_64F);

        cvCameraMatrix = sofa2cv(m_intrinsicData->getValue().getCameraMatrix());

//                std::cout<< "pos3d :: " << pos3d << std::endl;
//                std::cout<< "pos2d :: " << pos2d << std::endl;
//                std::cout<< "cvCameraMatrix :: " << cvCameraMatrix << std::endl;

        cv::Mat rvec, tvec;
        //        cv::Mat rvec(4,4,CV_64F),tvec(1,3,CV_64F);
        //        cv::solvePnP(pos3d, pos2d, camMatrix, cv::Mat(1,4,CV_64F,0.0), rvec, tvec, false, CV_EPNP ); // use if opencv2

        cv::solvePnP(pos3d, pos2d, cvCameraMatrix, cv::Mat(1, 4, CV_64F, 0.0), rvec, tvec, false, cv::SOLVEPNP_EPNP);
//        std::cout << "Calibration performed" << std::endl;
//        std::cout<< "rvec :: " << rvec << std::endl;
//        std::cout<< "tvec :: " << tvec << std::endl;

//        PoseData camera_pose(rvec, tvec);



        m_extrinsic->setValue(extrinsicsCV2GL(cvCameraMatrix, rvec, tvec));

    }

    void doBinding() {
        //TODO
        for (unsigned i=0;i<m_select_calib.size();i++) {
            if (m_select_calib[i]) {
                m_binding_click = i;
                return;
            }
        }

        for (unsigned i=0;i<m_select_calib.size();i++) {
            m_select_calib[i] = 1;
        }
        //finished binding
        m_binding_click = -1;
        return;
    }

    void doCalibrateCamera() {
        if (m_intrinsicData == NULL) return;

        // Defining the world coordinates for 3D points
        cv::vector<cv::vector<cv::Point3f> > objp;

        //we create 3d points assuming the chessboard has been printed with dim = 1
        for (unsigned im=0;im<m_image_calib_pattern_size.size();im++) {
            cv::Size sz = m_image_calib_pattern_size[im];

            cv::vector<cv::Point3f> point_im;
            for (int i=0;i<sz.width;i++) {
                for (int j=0;j<sz.height;j++) {
                    point_im.push_back(cv::Point3f(j,i,0));
                }
            }
            objp.push_back(point_im);
        }


//        for (unsigned i=0;i<m_image_calib_points.size();i++)
//            std::cout << "3d:" << objp[i].size() << " 2d:" << m_image_calib_points[i].size() << std::endl;

//        std::cout << "IMAGE SIZE=" << m_image_calib_image_size[0].width << " "  << m_image_calib_image_size[0].height << std::endl;


//        cv::Mat cameraMatrix = cv::Mat::eye(3, 3, CV_64F);
//        cv::Mat distCoeffs = cv::Mat::zeros(8, 1, CV_64F);
        cv::vector<cv::Mat> rvecs, tvecs;

//         distCoeffs.at<double>(0,0) = -0.111744;
//         distCoeffs.at<double>(0,1) = 1.505416;
//         distCoeffs.at<double>(0,2) = -0.003552;
//         distCoeffs.at<double>(0,3) = 0.005262;
//         distCoeffs.at<double>(0,4) = -6.800295;


//        cv::calibrateCamera(objp,
//                            m_image_calib_points,
//                            m_image_calib_image_size[0],
//                            cameraMatrix,
//                            distCoeffs,
//                            rvecs, tvecs);

        cv::Mat cameraMatrix,distCoeffs;

        m_intrisic_reprojection_error = cv::calibrateCamera(objp,
                                                            m_image_calib_points,
                                                            m_image_calib_image_size[0],
                                                            cameraMatrix, distCoeffs, rvecs, tvecs);

        m_intrinsicData->beginEdit() = image::IntrinsicMatrixData(
                    cameraMatrix.at<double>(0,0),
                    cameraMatrix.at<double>(0,1),
                    cameraMatrix.at<double>(0,2),
                    cameraMatrix.at<double>(1,1),
                    cameraMatrix.at<double>(1,2));
        m_intrinsicData->endEdit();
    }

    void drawMenuCalibIntrinsic() {
        if (m_image == NULL) return;
        if (m_image->getValue().asCVMat().cols == 0 || m_image->getValue().asCVMat().rows == 0) return;

        if (m_search_intrinsic) {
            if (ImGui::Button("Stop")) {
                m_search_intrinsic = false;
            }
        } else {
            if (ImGui::Button("Start")) {
                m_search_intrinsic = true;
            }

            ImGui::SameLine();
            if (m_image_calib_image_size.size()>=10) {
                if (ImGui::Button("Calibrate")) doCalibrateCamera();
            } else {
                ImGui::Text("You need at least 10 images captured");
            }
        }

        std::chrono::high_resolution_clock::time_point time = helper::AdvancedTimer::getTime();

        if (m_search_intrinsic && std::chrono::duration_cast<std::chrono::microseconds>(time - m_last_capture).count() > 1000000) {
            cv::Mat gray;
            cv::cvtColor(m_image->getValue().asCVMat(),gray,cv::COLOR_BGR2GRAY);
            cv::vector<cv::Point2f> points;
            bool find = cv::findChessboardCorners(gray, m_chess_board_size, points);

            if (find) {
//                cv::Size corners_size(11,11);
//                cv::Size zero_zone(-1,-1);
//                cv::TermCriteria criteria( cv::TermCriteria::EPS + cv::TermCriteria::COUNT, 40, 0.001 );
//                cv::cornerSubPix(gray,points,corners_size,zero_zone,criteria);

                take_picture(m_chess_board_size,gray,points);
                m_last_capture = time;
            }
        }

        int szx = m_chess_board_size.width;
        int szy = m_chess_board_size.height;

        ImGui::Text("Chessboard Size :");
//        ImGui::SameLine();
        ImGui::Indent();
        ImGui::PushItemWidth(60);
        if (ImGui::InputInt("##cbx",&szx)) {
            if (szx>2) m_chess_board_size.width = szx;
        }
        ImGui::PopItemWidth();
        ImGui::SameLine();
        ImGui::PushItemWidth(60);
//        ImGui::Indent();
        if (ImGui::InputInt("##cby",&szy)) {
            if (szy>2) m_chess_board_size.height = szy;
        }
        ImGui::PopItemWidth();
        ImGui::Unindent();
        if (m_intrisic_reprojection_error!=-1) {
            ImGui::Text("Reprojection Error %f : ", m_intrisic_reprojection_error);
        }

        ImGui::Text("Intrinsic Matrix :");
        auto w = m_intrinsicData->internalData().get<visual::BaseWidgetData>();
        if (w==NULL) {
            w = visual::WidgetFactory::getFactory()->create(m_intrinsicData);
            if (w) m_intrinsicData->internalData().template set<visual::BaseWidgetData>(w);
        }
        if (w) {
            ImGui::PushID(w.get());
            w->draw_widget(m_menu_panel_width,0);
            ImGui::PopID();
        }
        ImGui::Separator();

        for (unsigned i=0;i<m_image_calib_image_size.size();i++) {
            bool b = m_select_intrisic_calib == (int) i;

            ImGui::BeginChild("##intrinsic",ImVec2(0,0),ImGuiChildFlags_AutoResizeY|ImGuiChildFlags_Border|ImGuiChildFlags_FrameStyle);

            ImGui::PushID(m_image_calib_image_size.data()+i);
            if (ImGui::RadioButton("##selecmage",b)) {
                m_select_intrisic_calib = i;
            }
            ImGui::SameLine();
            ImGui::Text("Image %d", i);

            ImGui::SameLine();
            if (ImGui::Button("Delete")) {
                glDeleteTextures(1,&m_image_calib_texid[i]);

                m_image_calib_image_size.erase(m_image_calib_image_size.begin()+i);
                m_image_calib_pattern_size.erase(m_image_calib_pattern_size.begin()+i);
                m_image_calib_points.erase(m_image_calib_points.begin()+i);
                m_image_calib_texid.erase(m_image_calib_texid.begin()+i);
                if (m_select_intrisic_calib == (int) i) m_select_intrisic_calib = -1;

                ImGui::PopID();
                ImGui::EndChild();
                return;
            }

            ImGui::PopID();
            ImGui::EndChild();
        }
    }

    void drawMenuCalibExtrinsic() {
        if (m_2d_pos == NULL || m_3d_pos == NULL || m_intrinsicData == NULL || m_image==NULL || m_projection_matrix==NULL) {
            ImGui::Text("You Must select all components for calibration/rendering");
            return;
        }

        m_select_calib.resize(m_3d_pos->getValue().size(),true);

        auto & select_2d = m_2d_pos->beginEdit();
        select_2d.resize(m_3d_pos->getValue().size());

        if (m_binding_click == -1) {
            if (ImGui::Button("Bind")) {
                doBinding();
            }
        } else {
            if (ImGui::Button("Stop")) {
                m_binding_click = -1;
            }
        }

        unsigned select = 0;
        for (unsigned i=0;i<m_select_calib.size();i++)
            if (m_select_calib[i]) select++;

        ImGui::SameLine();
        if (m_binding_click==-1 && select>=6) {
            if (ImGui::Button("Calibrate")) {
                doCalibrationPnP();
            }
        } else {
            ImGui::Text("You need at least 6 points to perform PNP");
        }

        ImGui::Text("Extrinsic Matrix :");
        auto w = m_extrinsic->internalData().get<visual::BaseWidgetData>();
        if (w==NULL) {
            w = visual::WidgetFactory::getFactory()->create(m_extrinsic);
            if (w) m_extrinsic->internalData().template set<visual::BaseWidgetData>(w);
        }
        if (w) {
            ImGui::PushID(w.get());
            w->draw_widget(m_menu_panel_width,0);
            ImGui::PopID();
        }

        int * data = m_select_calib.data();
        ImGui::Separator();
        for (unsigned i=0;i<m_3d_pos->getValue().size();i++) {
            ImGui::PushID(&data[i]);
                bool s = data[i];
                if (ImGui::Checkbox("##SlectCalib",&s)) {
                    m_select_calib[i] = s;
                }
                ImGui::SameLine();

                if (m_binding_click == (int) i) {
                    ImGui::GetWindowDrawList()->AddRectFilled(
                            ImGui::GetCursorScreenPos(),
                            ImGui::GetCursorScreenPos() + ImVec2(ImGui::GetWindowSize().x, ImGui::GetTextLineHeight() + 10),
                            ImColor(100,200,100), ImGui::GetTextLineHeight() * 0.25f);
                }

                ImGui::Text("Point %d",i);

                ImGui::Text("3D : %f %f %f",m_3d_pos->getValue()[i][0],m_3d_pos->getValue()[i][1],m_3d_pos->getValue()[i][2]);
//                ImGui::SameLine();

                ImGui::Text("2D :");
                ImGui::SameLine();
                ImGui::PushItemWidth(40);
                ImGui::InputDouble("##x",&select_2d[i][0]);
                ImGui::PopItemWidth();
                ImGui::SameLine();
                ImGui::PushItemWidth(40);
                ImGui::InputDouble("##y",&select_2d[i][1]);
                ImGui::PopItemWidth();
                ImGui::Separator();
            ImGui::PopID();
        }

        ImGui::SetCursorPosY(m_menu_panel_height-20);
        if (ImGui::Button("Select All")) {
            for (unsigned i=0;i<m_select_calib.size();i++) m_select_calib[i] = 1;
        }
        ImGui::SameLine();
        if (ImGui::Button("Deselect All")) {
            for (unsigned i=0;i<m_select_calib.size();i++) m_select_calib[i] = 0;
        }

        m_2d_pos->endEdit();
    }

    void draw(visual::MainWindow * /*mw*/) override {
        if (isDirty())
            updateTexture();

        float rightMenu = ImGui::GetWindowWidth()-10-m_menu_panel_width;
        visual::Splitter("##Splitter", true, 4.0f, &m_menu_panel_width, &rightMenu, MINIMUM_SPLITTER_WIDTH, MINIMUM_SPLITTER_WIDTH);

        ImGui::BeginChild("LeftPanel", ImVec2(m_menu_panel_width, 0), false);
            float upMenu = ImGui::GetWindowHeight()-m_menu_panel_height-10;
            visual::Splitter("##SplitterHeight", false, 4.0f, &m_menu_panel_height, &upMenu, MINIMUM_SPLITTER_WIDTH, MINIMUM_SPLITTER_WIDTH);

            ImGui::BeginChild("Info", ImVec2(m_menu_panel_width, m_menu_panel_height), false);

                ImGui::BeginTabBar("calibtab");

                if (ImGui::BeginTabItem("View")) {
                    m_tab_selected = VIEW;
                    drawMenuView();
                    ImGui::EndTabItem();
                }

                if (ImGui::BeginTabItem("Intrinsic")) {
                    m_tab_selected = INTRINSIC;
                    drawMenuCalibIntrinsic();
                    ImGui::EndTabItem();
                }

                if (ImGui::BeginTabItem("Extrinsic")) {
                    m_tab_selected = EXTRINSIC;
                    drawMenuCalibExtrinsic();
                    m_show_2d = m_binding_click == -1;
                    ImGui::EndTabItem();
                }


                ImGui::EndTabBar();

            ImGui::EndChild();


            ImGui::BeginChild("GLGlobalCamera", ImVec2(m_menu_panel_width, upMenu), false);
                ImVec2 screenSizeMini = ImGui::GetContentRegionAvail();

                if (m_tab_selected == INTRINSIC) {
                    if (CanUseGlExtension( "GL_ARB_vertex_buffer_object" ))
                        drawMiniIntrisic(screenSizeMini);
                } else {
                    if (CanUseGlExtension( "GL_ARB_vertex_buffer_object" ))
                        doDrawMiniGl(screenSizeMini);
                }
            ImGui::EndChild();
        ImGui::EndChild();
        ImGui::SameLine();


        ImGui::BeginChild("OpenGL", ImVec2(rightMenu, 0));
            ImVec2 screenSize = ImGui::GetContentRegionAvail();

            if (m_tab_selected == VIEW) {
                drawViewSelection();
            } else if (m_tab_selected == INTRINSIC) {
                if (CanUseGlExtension( "GL_ARB_vertex_buffer_object" ))
                    drawIntrisic(screenSize);
            } else if (m_tab_selected == EXTRINSIC) {
                gl_corner=ImGui::GetCursorScreenPos();
                if (CanUseGlExtension( "GL_ARB_vertex_buffer_object" ))
                    doDraw3D(screenSize);
            }
        ImGui::EndChild();



        //            auto gl_corner = ImGui::GetCursorScreenPos();
        auto mouse_pos = ImGui::GetMousePos();
        ImVec2 screen_mouse_pos(mouse_pos.x,mouse_pos.y);
        handleMouseEvents(screen_mouse_pos);
    }

    void handleMouseEvents(const ImVec2 & mouse_pos) {
        //Capture mouse event for GL camera settings
        ImGui::SetItemUsingMouseWheel();

        if(ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
            mouseLeftPressed(mouse_pos.x,mouse_pos.y);
        } else if(ImGui::IsMouseClicked(ImGuiMouseButton_Right)) {
            mouseRightPressed(mouse_pos.x,mouse_pos.y);
        } else if (ImGui::IsMouseDragging(ImGuiMouseButton_Left)) {
            mouseMoveEvent(mouse_pos.x,mouse_pos.y);
        } else if (ImGui::IsMouseDragging(ImGuiMouseButton_Right)) {
            mouseMoveEvent(mouse_pos.x,mouse_pos.y);
        } else if (ImGui::IsMouseReleased(ImGuiMouseButton_Left)) {
            mouseLeftReleased();
        } else if (ImGui::IsMouseReleased(ImGuiMouseButton_Left)) {
            mouseRightReleased();
        }

        float MW = ImGui::GetIO().MouseWheel;
        if(MW != 0.0) wheelEvent(mouse_pos.x,mouse_pos.y,ImGui::GetIO().MouseWheel);
    }

    inline void mouseLeftPressed(int x, int y) {
        m_camera_mode = 0;
        m_x = x;
        m_y = y;

        if (m_tab_selected == INTRINSIC) return;

        if (m_binding_click != -1) {
            if (m_2d_pos == NULL) return;
            if (x<m_menu_panel_width) return;

            m_select_calib[m_binding_click] = 0;
            auto & select_2d = m_2d_pos->beginEdit();
            select_2d[m_binding_click] = Vec2d(m_image_width*(x-gl_corner.x)/m_viewportSize.x,
                                                 m_image_height*(y-gl_corner.y)/m_viewportSize.y);
            m_2d_pos->endEdit();
            doBinding();
            return;
        }

        //resizing menu
        if (x<m_menu_panel_width+20 && x>m_menu_panel_width-20) return;

        if (x>m_menu_panel_width) {
            if (m_tab_selected == VIEW) return;
            if (m_extrinsic==NULL) return;
            auto & cam = m_extrinsic->getValue();
            m_clicked_position = cam.getCenter();
            m_clicked_orientation = cam.getOrientation();
            m_camera_mode = 1;
            return;
        }

        if (y>m_menu_panel_height+40) {
            m_clicked_position = m_mini_cam_euler;
            m_camera_mode = 3;
        }
    }

    void wheelEvent(int x, int y,double delta) {
        m_camera_mode = 0;

        if (m_tab_selected == INTRINSIC) return;

        if (x>m_menu_panel_width) {
            if (m_tab_selected == VIEW) return;
            if (m_extrinsic==NULL) return;
            zoomCamera(delta * 50);
        } else if (y>m_menu_panel_height) {
            zoomMiniCamera(delta * 50);
        }
    }

    void mouseRightPressed(int x, int y) {
        m_camera_mode = 0;
        m_x = x;
        m_y = y;

        if (m_tab_selected == INTRINSIC) return;

        if (x>m_menu_panel_width) {
            if (m_tab_selected == VIEW) return;
            if (m_extrinsic == NULL)  return;

            auto & cam = m_extrinsic->getValue();
            m_clicked_position = cam.getCenter();
            m_clicked_orientation = cam.getOrientation();
            m_camera_mode = 2;
        } else if (y>m_menu_panel_height) {
            m_clicked_position = m_mini_cam_euler;
            m_camera_mode = 4;
        }
    }

    void mouseLeftReleased() {
        m_camera_mode = 0;
    }

    void mouseRightReleased() {
        m_camera_mode = 0;
    }

    void mouseMoveEvent(int x, int y) {
        if (m_binding_click != -1) return;

        int dx = x-m_x;
        int dy = y-m_y;

        if (m_camera_mode == 1) {
            rotateCamera(dx, dy);
        } else if (m_camera_mode == 2) {
            translateCamera(dx, dy);
        } else if (m_camera_mode == 3) {
            rotateMiniCamera(dx, dy);
        } else if (m_camera_mode == 4) {
            translateMiniCamera(dx, dy);
        } else if (m_camera_mode == 5) {
            zoomMiniCamera(dy);
        }
    }

    void zoomCamera(int dy) {
        double simulation_size = m_bbox.norm();

        auto & cam = m_extrinsic->beginEdit();
        Vector3 Z = cam.getOrientation().rotate(Vector3(0, 0, -1));
        cam.getCenter() = cam.getCenter() + Z*dy*simulation_size*0.0002;
        m_extrinsic->endEdit();
    }

    void rotateCamera(int dx, int dy) {
//        Vector3 Z = m_orientation.rotate(Vector3(0, 0, 1));
        Quat qx = Quat(Vector3(0, 1, 0), dx * -0.002);
        Quat qy = Quat(Vector3(1, 0, 0), dy * -0.002);

        auto & cam = m_extrinsic->beginEdit();
        cam.getOrientation() = m_clicked_orientation * qx * qy;
//        Vector3 newZ = cam.getOrientation().rotate(Vector3(0, 0, 1));

//        double simulation_size = m_bbox.norm();
//        cam.getCenter() = m_cam_clicked_position - Z*simulation_size*0.5 + newZ*simulation_size*0.5;

        m_extrinsic->endEdit();
    }

    void translateCamera(int dx, int dy) {
        double simulation_size = m_bbox.norm();

        Vector3 X = m_clicked_orientation.rotate(Vector3(1, 0, 0)) * 0.001 * simulation_size;
        Vector3 Y = m_clicked_orientation.rotate(Vector3(0, 1, 0)) * 0.001 * simulation_size;

        auto & cam = m_extrinsic->beginEdit();
        cam.getCenter() = m_clicked_position - X * dx + Y * dy;
        m_extrinsic->endEdit();
    }


    void rotateMiniCamera(int dx, int dy) {
        Quat ori = Quat::fromEuler(m_clicked_position[0],m_clicked_position[1],m_clicked_position[2]);

        ori=ori * Quat(Vec3d(0,1,0),-dx*0.01) * Quat(Vec3d(1,0,0),dy*0.01);
        m_mini_cam_euler = ori.toEulerVector();
    }

    void translateMiniCamera(int /*dx*/, int dy) {
        Quat ori = Quat::fromEuler(m_clicked_position[0],m_clicked_position[1],m_clicked_position[2]);

        ori=ori * Quat(Vec3d(0,0,1),dy*0.01);
        m_mini_cam_euler = ori.toEulerVector();
    }

    void zoomMiniCamera(int dy) {
        m_mini_cam_dist -= 0.01*dy;
        if (m_mini_cam_dist<0.01) m_mini_cam_dist = 0.01;
    }

private:
    unsigned m_textureImage;
    unsigned m_image_width;
    unsigned m_image_height;
    unsigned m_image_channel;
    unsigned m_image_nmodifs;

    GLuint m_frameBuff,m_frameTexture,m_frameDepth;
    GLuint m_miniFrameBuff,m_miniFrameTexture,m_miniFrameDepth;
    GLuint m_imageTexture;

    ImVec2 m_viewportSize;
    ImVec2 m_mini_viewportSize;

    float m_menu_panel_width;
    float m_menu_panel_height;

    core::DataNode<image::IntrinsicMatrixData>::SPtr m_intrinsicData;
    core::DataNode<std::vector<Vec2d> >::SPtr m_2d_pos;
    core::DataNode<std::vector<Vec3d> >::SPtr m_3d_pos;
    core::DataNode<image::ProjectionMatrixData >::SPtr m_projection_matrix;
    core::DataNode<opencv::OpenCVImageData>::SPtr m_image;
    core::DataNode<Rigid3d>::SPtr m_extrinsic;

    Mat4x4 m_viewmatrix;
    Mat4x4 m_projmatrix;

    double m_znear;
    double m_zfar;
    double m_radius;
    double m_depth;

    int m_camera_mode;
    int m_x,m_y;

    Vector3 m_clicked_position;
    Quat    m_clicked_orientation;

    gl::BoundingBox m_bbox;

    std::vector<int> m_select_calib;
//    std::vector<Vec2d> m_select_2d;

//    Vec3d m_mini_cam_position;
//    Quatd m_mini_cam_orientation;

    int m_binding_click;

    double m_mini_cam_dist;
    Vec3d m_mini_cam_euler;

    Vec3d m_c0,m_c1,m_c2,m_c3;

    ImVec2 gl_corner;

    bool m_show_2d;

    cv::Size m_chess_board_size;

    std::vector<cv::Size> m_image_calib_image_size;
    std::vector<cv::Size> m_image_calib_pattern_size;
    std::vector<GLuint> m_image_calib_texid;
    std::vector<cv::vector<cv::Point2f> > m_image_calib_points;

    int m_select_intrisic_calib;
    bool m_search_intrinsic;

    std::chrono::high_resolution_clock::time_point m_last_capture;

    double m_intrisic_reprojection_error;

    TAB_SELECTED m_tab_selected;
};


}
