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

namespace assist::cv {

class PnPCalibrationGui : public visual::BaseCustomGUI {
public:


    PnPCalibrationGui()
    : m_leftPaneWidth(200)
    , m_intrinsicData(NULL)
    , m_3d_pos(NULL)
    , m_projection_matrix(NULL)
    , m_textureImage(0)
    {
        m_imageTexture = 0;
        m_frameBuff = 0;
        m_image_width = 0;
        m_image_height = 0;
        m_image_channel = 0;
        m_image_nmodifs = 0;
    }

    virtual ~PnPCalibrationGui()	{
        deleteBuffers();
    }

    void deleteBuffers() {
        if (m_imageTexture) glDeleteTextures(1,&m_imageTexture);
        if (m_frameBuff) glDeleteFramebuffers(1,&m_frameBuff);

        m_imageTexture = 0;
        m_frameBuff = 0;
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


    void initVisual(const ImVec2 & screenSize) {
        deleteBuffers();

        glGenFramebuffers(1, &m_frameBuff);
        glBindFramebuffer(GL_FRAMEBUFFER, m_frameBuff);

        glGenTextures(1, &m_imageTexture);
        glBindTexture(GL_TEXTURE_2D, m_imageTexture);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA ,  screenSize.x, screenSize.y, 0, GL_RGBA, GL_UNSIGNED_BYTE, NULL);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, m_imageTexture, 0);

        // Set the list of draw buffers.
        GLenum DrawBuffers[1] = {GL_COLOR_ATTACHMENT0};
        glDrawBuffers(1, DrawBuffers); // "1" is the size of DrawBuffers

        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        m_viewportSize = screenSize;
    }

    void compute_output_projection() {
        const image::ProjectionMatrixData & out = m_projection_matrix->getValue();
        out.decompose(m_Pcam,m_Rcam,m_K);

        double depth = 10;//
        Vector3 C = out.get3DFrom2DPosition(0,0,depth);
        Vector3 X = out.get3DFrom2DPosition(m_viewportSize.x,0,depth) - C;
        Vector3 Y = out.get3DFrom2DPosition(0,m_viewportSize.y,depth) - C;

        m_c0 = C;
        m_c1 = C + Y;
        m_c2 = C + X + Y;
        m_c3 = C + X;
    }


    void compute_camera_opengl() {
        image::ProjectionMatrixData P(m_intrinsicData->getValue(),m_extrinsic);

//        m_znear = std::numeric_limits<double>::max();
//        m_zfar = std::numeric_limits<double>::min();

        m_bbox.clear();
        for (unsigned i=0;i<m_3d_pos->getValue().size();i++) {
            m_bbox.include(m_3d_pos->getValue()[i]);
        }

//        m_bbox.include(m_Pcam);
//        m_bbox.include(m_c0);
//        m_bbox.include(m_c1);
//        m_bbox.include(m_c2);
//        m_bbox.include(m_c3);


        m_znear = 0;
        m_zfar = 1000;//(m_bbox.maxBBox() - m_extrinsic.getCenter()).norm();

        Matrix3 ori;
        m_extrinsic.getOrientation().toMatrix(ori);

        P.build_opengl_projection_matrix(m_K,m_projmatrix.ptr(),m_viewportSize.x,m_viewportSize.y,m_znear,m_zfar);
        P.build_opengl_modelview_matrix(m_extrinsic.getCenter(),ori,m_viewmatrix.ptr());

        std::cout << m_viewmatrix << std::endl;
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
        const auto & image = m_image->getValue();
        m_nmodifs = m_image->getNumberOfModification();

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

    void doDraw() {
        if (m_3d_pos == NULL || m_intrinsicData == NULL || m_image==NULL || m_projection_matrix==NULL) {
            ImGui::Text("You Must select all components for calibration/rendering");
            return;
        }

        ImVec2 screenSize = ImGui::GetWindowSize();

        if (m_viewportSize.x != screenSize.x || m_viewportSize.y != screenSize.y) {
            initVisual(screenSize);
        }

        glBindFramebuffer(GL_FRAMEBUFFER, m_frameBuff);
        glBindTexture(GL_TEXTURE_2D, m_imageTexture);

        glViewport(0, 0, m_viewportSize.x,m_viewportSize.y);

        // Poor filtering. Needed !
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);

        glClearColor(0,0,0,1);
        glClear(GL_COLOR_BUFFER_BIT);

        compute_output_projection();
        compute_camera_opengl();

        glMatrixMode(GL_PROJECTION);  // Select The Projection Matrix
        glLoadIdentity();                // Reset The Projection Matrix
        glMultMatrixd(m_projmatrix.ptr());

        glMatrixMode(GL_MODELVIEW);  // Select The Model View Matrix
        glLoadIdentity();               // Reset The Model View Matrix
        glMultMatrixd(m_viewmatrix.ptr());

        glDisable(GL_LIGHTING);
//        glDisable(GL_DEPTH);


        drawImage();
        drawPointCloud();
        glFlush();

        glBindTexture(GL_TEXTURE_2D, 0);
        glBindFramebuffer(GL_FRAMEBUFFER, 0);

        ImTextureID id = (ImTextureID) ((long)m_imageTexture); // first cast as long to avoid warning
        ImGui::Image(id, ImGui::GetWindowSize(), ImVec2(0, 1), ImVec2(1, 0)); //Draw opengl texture
    }

    void drawPointCloud() {
        auto & point_cloud = m_3d_pos->getValue();
        const double radius = m_bbox.norm() * 0.1;
        gl::DrawTool draw_tool;
        for (unsigned i = 0; i < point_cloud.size(); i++){
            draw_tool.drawSphere(point_cloud[i], radius, Vec4f(1,0,0,1));
        }
    }


    void drawImage() {
        Vec3d Pcam = m_Pcam;

        Vec4f color(1,1,1,1);
        assist::gl::DrawTool draw_tool;
        draw_tool.drawLine(Pcam,m_c0,color);
        draw_tool.drawLine(Pcam,m_c1,color);
        draw_tool.drawLine(Pcam,m_c2,color);
        draw_tool.drawLine(Pcam,m_c3,color);

        if (isDirty()) updateTexture();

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

        names.push_back("");
        objects.push_back(NULL);

        unsigned selected = std::numeric_limits<unsigned>::max();
        for (auto it=core::Context::getRootContext()->getNodes().cbegin();it!=core::Context::getRootContext()->getNodes().cend();it++) {
            if (auto d = std::dynamic_pointer_cast<TYPE>(it->second)) {
                if (d.get() == selection.get()) selected = objects.size();
                names.push_back(d->getName());
                objects.push_back(d);
            }
        }

        if (names.empty()) {
            std::string error("You must create a ");
            error += core::helper::NameDecoder::decodeFullName(typeid(TYPE));
            ImGui::Text("%s", error.c_str());
            return;
        } else if (objects.size() == 2) {
            selection = objects[1];
        }

        ImGui::PushItemWidth(ImGui::CalcTextSize("Minimum-size").x * 1.5);
        if(visual::comboSelection(names,selected,title)) {
            if (selected<objects.size()) {
                selection = objects[selected];
            }
        }
        ImGui::PopItemWidth();

        if (selection==NULL) return;
        auto w = selection->internalData().template get<visual::BaseWidgetData>();
        if (w) {
            ImGui::PushID(w.get());
            w->draw_widget(0,0);
            ImGui::PopID();
        }
    }

    void ShowMenu() {
        ImGui::Text("Intrinsic Data:");
        ShowSelection<core::DataNode<image::IntrinsicMatrixData> >("Intrinsic Matrix",m_intrinsicData);
        ImGui::Separator();

        ImGui::Text("3D position:");
        ShowSelection<core::DataNode<std::vector<Vec3d> > >("3D Position",m_3d_pos);
        ImGui::Separator();

        ImGui::Text("ProjectionMatrix:");
        ShowSelection<core::DataNode<image::ProjectionMatrixData > >("ProjectionMatrix",m_projection_matrix);
        ImGui::Separator();

        ImGui::Text("Image:");
        ShowSelection<core::DataNode<opencv::OpenCVImageData> >("Image",m_image);
        ImGui::Separator();

        ImGui::Text("Camera Pos %f %f %f",m_extrinsic.getCenter()[0],m_extrinsic.getCenter()[1],m_extrinsic.getCenter()[2]);
        ImGui::Text("Camera Ori %f %f %f %f",m_extrinsic.getOrientation()[0],m_extrinsic.getOrientation()[1],m_extrinsic.getOrientation()[2],m_extrinsic.getOrientation()[3]);
        ImGui::Text("zNear %f zFar: %f",m_znear,m_zfar);

        ImGui::Separator();
        ImGui::Text("Out Camera Pos %f %f %f",m_Pcam[0],m_Pcam[1],m_Pcam[2]);
        Quat q;
        q.fromMatrix(m_Rcam);
        ImGui::Text("Out Camera Ori %f %f %f %f",q[0],q[1],q[2],q[3]);
        ImGui::Text("corner0 %f %f %d",m_c0[0],m_c0[1],m_c0[2]);
        ImGui::Text("corner1 %f %f %d",m_c1[0],m_c1[1],m_c1[2]);
        ImGui::Text("corner2 %f %f %d",m_c2[0],m_c2[1],m_c2[2]);
        ImGui::Text("corner3 %f %f %d",m_c3[0],m_c3[1],m_c3[2]);


    }

    void draw(visual::MainWindow * /*mw*/) override {
        float rightMenu = ImGui::GetWindowWidth()-100-m_leftPaneWidth;
        visual::Splitter("##Splitter", true, 4.0f, &m_leftPaneWidth, &rightMenu, MINIMUM_SPLITTER_WIDTH, MINIMUM_SPLITTER_WIDTH);

        ImGui::BeginChild("Info", ImVec2(m_leftPaneWidth, 0), false);
            ShowMenu();
        ImGui::EndChild();
        ImGui::SameLine();


        ImGui::BeginChild("OpenGL");
            auto gl_corner = ImGui::GetCursorScreenPos();
            auto mouse_pos = ImGui::GetMousePos();
            ImVec2 screen_mouse_pos(mouse_pos.x - gl_corner.x,mouse_pos.y - gl_corner.y);

            ImGui::BeginChild("Render",ImVec2(0,0),false,ImGuiWindowFlags_NoMove);
                if (CanUseGlExtension( "GL_ARB_vertex_buffer_object" )) doDraw();
                handleMouseEvents(screen_mouse_pos);
            ImGui::EndChild();

        ImGui::EndChild();
    }

    void handleMouseEvents(const ImVec2 & mouse_pos) {
        //Capture mouse event for GL camera settings
        ImGui::SetItemUsingMouseWheel();

        if(m_mouseClicked || ImGui::IsItemHovered()) {
            if(ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
                m_mouseClicked = true;
                mouseLeftPressed(mouse_pos.x,mouse_pos.y);
            } else if(ImGui::IsMouseClicked(ImGuiMouseButton_Right)) {
                m_mouseClicked = true;
                mouseRightPressed(mouse_pos.x,mouse_pos.y);
            } else if (ImGui::IsMouseDragging(ImGuiMouseButton_Left)) {
                mouseMoveEvent(mouse_pos.x,mouse_pos.y);
            } else if (ImGui::IsMouseDragging(ImGuiMouseButton_Right)) {
                mouseMoveEvent(mouse_pos.x,mouse_pos.y);
            } else if (ImGui::IsMouseReleased(ImGuiMouseButton_Left)) {
                m_mouseClicked = false;
                mouseLeftReleased();
            } else if (ImGui::IsMouseReleased(ImGuiMouseButton_Left)) {
                m_mouseClicked = false;
                mouseRightReleased();
            }

            float MW = ImGui::GetIO().MouseWheel;
            if(MW != 0.0) wheelEvent(ImGui::GetIO().MouseWheel);
        }
    }

    inline void mouseLeftPressed(int x, int y) {
        m_x = x;
        m_y = y;

        m_clicked_position = m_extrinsic.getCenter();
        m_clicked_orientation = m_extrinsic.getOrientation();

        m_camera_mode = 1;
    }

    void wheelEvent(double delta) {
        m_camera_mode = 0;
        zoomCamera(delta * 50);
    }

    void mouseRightPressed(int x, int y) {
        m_x = x;
        m_y = y;

        m_clicked_position = m_extrinsic.getCenter();
        m_clicked_orientation = m_extrinsic.getOrientation();

        m_camera_mode = 2;
    }

    void mouseLeftReleased() {
        m_camera_mode = 0;
    }

    void mouseRightReleased() {
        m_camera_mode = 0;
    }

    void mouseMoveEvent(int x, int y) {
        int dx = x-m_x;
        int dy = y-m_y;

        if (m_camera_mode == 1) rotateCamera(dx, dy);
        else if (m_camera_mode == 2) translateCamera(dx, dy);
        else if (m_camera_mode == 3) zoomCamera(dy);
    }

    void rotateCamera(int dx, int dy) {
        Vector3 Z = m_clicked_orientation.rotate(Vector3(0, 0, 1));
        Quat qx = Quat(Vector3(0, 1, 0), dx * -0.002);
        Quat qy = Quat(Vector3(1, 0, 0), dy * -0.002);

        m_extrinsic.getOrientation() = m_clicked_orientation * qx * qy;
        Vector3 newZ = m_extrinsic.getOrientation().rotate(Vector3(0, 0, 1));

        double simulation_size = m_bbox.norm();
        m_extrinsic.getCenter() = m_clicked_position - Z*simulation_size*0.5 + newZ*simulation_size*0.5;
    }

    void translateCamera(int dx, int dy) {
        double simulation_size = m_bbox.norm();

        Vector3 X = m_extrinsic.getOrientation().rotate(Vector3(1, 0, 0)) * 0.001 * simulation_size;
        Vector3 Y = m_extrinsic.getOrientation().rotate(Vector3(0, 1, 0)) * 0.001 * simulation_size;

        m_extrinsic.getCenter() = m_clicked_position - X * dx + Y * dy;
    }

    void zoomCamera(int dy) {
        double simulation_size = m_bbox.norm();

        Vector3 Z = m_extrinsic.getOrientation().rotate(Vector3(0, 0, -1));

        m_extrinsic.getCenter() = m_extrinsic.getCenter() - Z*dy*simulation_size*0.002;
    }


private:
    unsigned m_textureImage;
    unsigned m_image_width;
    unsigned m_image_height;
    unsigned m_image_channel;
    unsigned m_image_nmodifs;

    GLuint m_frameBuff;
    GLuint m_imageTexture;

    ImVec2 m_viewportSize;
    bool m_mouseClicked;

    float m_leftPaneWidth;
    unsigned m_width;
    unsigned m_height;
    unsigned m_channel;
    unsigned m_nmodifs;
    core::DataNode<image::IntrinsicMatrixData>::SPtr m_intrinsicData;
    core::DataNode<std::vector<Vec3d> >::SPtr m_3d_pos;
    core::DataNode<image::ProjectionMatrixData >::SPtr m_projection_matrix;
    core::DataNode<opencv::OpenCVImageData>::SPtr m_image;

    Mat4x4 m_viewmatrix;
    Mat4x4 m_projmatrix;

    Rigid3d m_extrinsic;

    double m_znear;
    double m_zfar;

    Vector3 m_clicked_position;
    Quat    m_clicked_orientation;
    int m_camera_mode;
    int m_x,m_y;


    gl::BoundingBox m_bbox;

    //params of the output projection
    Mat3x3 m_K;
    Vec3d m_Pcam;
    Mat3x3 m_Rcam;
    Vec3d m_c0,m_c1,m_c2,m_c3;



};


}
