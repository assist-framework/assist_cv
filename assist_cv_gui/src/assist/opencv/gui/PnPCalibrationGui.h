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
#include <vector>

namespace assist::opencv {

class PnPCalibrationGui : public visual::BaseCustomGUI {
public:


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

        m_frameTexture = 0;
        m_frameBuff = 0;

        m_miniFrameTexture = 0;
        m_miniFrameBuff = 0;

        m_mini_viewportSize = ImVec2(0,0);
        m_viewportSize = ImVec2(0,0);

        m_rcam_dist = 0.1;
        m_rcam_mouse = Vec3d();
        m_rcam_mouse_click = Vec3d();

        m_menu_panel_width = 200;
        m_menu_panel_height = 600;

        m_znear = 0.0;
        m_zfar = 1000.0;

        m_radius = 0.1;

        m_binding_click = -1;

        m_depth = 50;
    }

    virtual ~PnPCalibrationGui()	{
        if (m_imageTexture) glDeleteTextures(1,&m_imageTexture);
        if (m_frameBuff) glDeleteFramebuffers(1,&m_frameBuff);

        if (m_miniFrameTexture) glDeleteTextures(1,&m_miniFrameTexture);
        if (m_miniFrameBuff) glDeleteFramebuffers(1,&m_miniFrameBuff);

        if (m_textureImage) glDeleteFramebuffers(1,&m_textureImage);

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

    void initVisual(const ImVec2 & screenSize,GLuint & fb,GLuint & ft,ImVec2 & vp) {
        std::cout << "INIT VISUAL" << std::endl;
        if (fb) glDeleteTextures(1,&ft);
        if (ft) glDeleteFramebuffers(1,&fb);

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

        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        vp = screenSize;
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

    void doDrawMiniGl(const ImVec2 & screenSize) {
//        ImVec2 screenSize = ImGui::GetContentRegionAvail();

        if (m_mini_viewportSize.x != screenSize.x || m_mini_viewportSize.y != screenSize.y) {
            initVisual(screenSize,m_miniFrameBuff,m_miniFrameTexture,m_mini_viewportSize);
        }

        glBindFramebuffer(GL_FRAMEBUFFER, m_miniFrameBuff);
        glBindTexture(GL_TEXTURE_2D, m_miniFrameTexture);

        glViewport(0, 0, m_mini_viewportSize.x,m_mini_viewportSize.y);

        // Poor filtering. Needed !
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);

        glClearColor(0,0,0,1);
        glClear(GL_COLOR_BUFFER_BIT);

        glMatrixMode(GL_PROJECTION);  // Select The Projection Matrix
        glLoadIdentity();                // Reset The Projection Matrix
        glMatrixMode(GL_MODELVIEW);  // Select The Model View Matrix
        glLoadIdentity();

        gluPerspective(40.0,
                       (GLdouble) screenSize.x / (GLdouble) screenSize.y,
                       0.001 * m_bbox.norm(),
                       100.0 * m_bbox.norm());


        const Quat & ori = m_mini_cam_orientation;
        const Vector3 & pos = m_mini_cam_position;

        Vector3 Y = ori.rotate(Vector3(0, 1, 0));
        Vector3 Z = ori.rotate(Vector3(0, 0, -1));

        Vector3 camera_lookAt = pos + Z;

        gluLookAt(pos[0], pos[1], pos[2],
                  camera_lookAt[0], camera_lookAt[1], camera_lookAt[2],
                  Y[0], Y[1], Y[2]);

        glDisable(GL_LIGHTING);
        glEnable(GL_DEPTH_TEST);


        drawImage();
        drawPointCloud();
        glFlush();

        glBindTexture(GL_TEXTURE_2D, 0);
        glBindFramebuffer(GL_FRAMEBUFFER, 0);

    }

    void doDraw(const ImVec2 & screenSize) {
        if (m_3d_pos == NULL || m_intrinsicData == NULL || m_image==NULL || m_projection_matrix==NULL) {
            ImGui::Text("You Must select all components for calibration/rendering");
            return;
        }

//        ImVec2 screenSize = ImGui::GetWindowSize();

        if (m_viewportSize.x != screenSize.x || m_viewportSize.y != screenSize.y) {
            initVisual(screenSize,m_frameBuff,m_frameTexture,m_viewportSize);
        }

        glBindFramebuffer(GL_FRAMEBUFFER, m_frameBuff);
        glBindTexture(GL_TEXTURE_2D, m_frameTexture);

        glViewport(0, 0, m_viewportSize.x,m_viewportSize.y);

        // Poor filtering. Needed !
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);

        glClearColor(0,0,0,1);
        glClear(GL_COLOR_BUFFER_BIT);

        compute_camera_opengl();

        glMatrixMode(GL_PROJECTION);  // Select The Projection Matrix
        glLoadIdentity();                // Reset The Projection Matrix
        glMultMatrixd(m_projmatrix.ptr());

        glMatrixMode(GL_MODELVIEW);  // Select The Model View Matrix
        glLoadIdentity();               // Reset The Model View Matrix
        glMultMatrixd(m_viewmatrix.ptr());

        glDisable(GL_LIGHTING);
        glDisable(GL_DEPTH_TEST);


        drawImage();
        drawPointCloud();
        glFlush();

        glBindTexture(GL_TEXTURE_2D, 0);
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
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
        Vec3d Pcam = m_extrinsic->getValue().getCenter();

        Vec3d m_c0,m_c1,m_c2,m_c3;
        Vector3 C = m_projection_matrix->getValue().get3DFrom2DPosition(0,0,m_depth);
        Vector3 X = m_projection_matrix->getValue().get3DFrom2DPosition(m_viewportSize.x,0,m_depth) - C;
        Vector3 Y = m_projection_matrix->getValue().get3DFrom2DPosition(0,m_viewportSize.y,m_depth) - C;

        m_c0 = C;
        m_c1 = C + Y;
        m_c2 = C + X + Y;
        m_c3 = C + X;


        Vec4f color(1,1,1,1);
        assist::gl::DrawTool draw_tool;
        draw_tool.drawLine(Pcam,m_c0,color);
        draw_tool.drawLine(Pcam,m_c1,color);
        draw_tool.drawLine(Pcam,m_c2,color);
        draw_tool.drawLine(Pcam,m_c3,color);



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

    void drawMenuView() {
        ImGui::Text("Intrinsic Data:");
        ShowSelection<core::DataNode<image::IntrinsicMatrixData> >("Intrinsic Matrix",m_intrinsicData);
        ImGui::Separator();

        ImGui::Text("Extrinsic Data:");
        ShowSelection<core::DataNode<Rigid3d> >("Extrinsic Matrix",m_extrinsic);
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

        ImGui::InputDouble("zNear",&m_znear);
        ImGui::InputDouble("zFar",&m_zfar);
        ImGui::InputDouble("radius",&m_radius);
    }

    void doCalibration() {
        cv::vector<cv::Point3d> pos3d;
        cv::vector<cv::Point2d> pos2d;

        for (unsigned i=0;i<m_select_calib.size();i++) {
            if (m_select_calib[i]) {
                cv::Point3d outputPos3d(m_3d_pos->getValue()[i][0], m_3d_pos->getValue()[i][1], m_3d_pos->getValue()[i][2]);
                pos3d.push_back(outputPos3d);

                cv::Point2d outputPos2d(m_select_2d[i][0], m_select_2d[i][1]);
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

        calibrationOpenCV(pos3d, pos2d);
    }

    void calibrationOpenCV(const cv::vector<cv::Point3d>& pos3d, const cv::vector<cv::Point2d>& pos2d) {
        if (m_intrinsicData->getValue().getX0() == 0 || m_intrinsicData->getValue().getY0() == 0) return;

        // model matrix based on img size
        cv::Mat cvCameraMatrix(3, 3, CV_64F);

        cvCameraMatrix = sofa2cv(m_intrinsicData->getValue().getCameraMatrix());

        //        std::cout<< "pos3d :: " << pos3d << std::endl;
        //        std::cout<< "pos2d :: " << pos2d << std::endl;
        //        std::cout<< "cvCameraMatrix :: " << cvCameraMatrix << std::endl;

        cv::Mat rvec, tvec;
        //        cv::Mat rvec(4,4,CV_64F),tvec(1,3,CV_64F);
        //        cv::solvePnP(pos3d, pos2d, camMatrix, cv::Mat(1,4,CV_64F,0.0), rvec, tvec, false, CV_EPNP ); // use if opencv2

        cv::solvePnP(pos3d, pos2d, cvCameraMatrix, cv::Mat(1, 4, CV_64F, 0.0), rvec, tvec, false, cv::SOLVEPNP_EPNP);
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

    void drawMenuCalib() {
        if (m_3d_pos == NULL || m_intrinsicData == NULL || m_image==NULL || m_projection_matrix==NULL) {
            ImGui::Text("You Must select all components for calibration/rendering");
            return;
        }

        m_select_calib.resize(m_3d_pos->getValue().size(),true);
        m_select_2d.resize(m_3d_pos->getValue().size());


        if (ImGui::Button("Select All")) {
            for (unsigned i=0;i<m_select_calib.size();i++) m_select_calib[i] = 1;
        }

        ImGui::SameLine();
        if (ImGui::Button("Bind")) {
            doBinding();
        }

        ImGui::SameLine();
        if (ImGui::Button("Calibrate")) {
            doCalibration();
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
                ImGui::InputDouble("##x",&m_select_2d[i][0]);
                ImGui::PopItemWidth();
                ImGui::SameLine();
                ImGui::PushItemWidth(40);
                ImGui::InputDouble("##y",&m_select_2d[i][1]);
                ImGui::PopItemWidth();
                ImGui::Separator();
            ImGui::PopID();
        }
    }

    void draw(visual::MainWindow * /*mw*/) override {
        if (isDirty()) updateTexture();

        float rightMenu = ImGui::GetWindowWidth()-10-m_menu_panel_width;
        visual::Splitter("##Splitter", true, 4.0f, &m_menu_panel_width, &rightMenu, MINIMUM_SPLITTER_WIDTH, MINIMUM_SPLITTER_WIDTH);

        ImGui::BeginChild("LeftPanel", ImVec2(m_menu_panel_width, 0), false);
            float upMenu = ImGui::GetWindowHeight()-m_menu_panel_height-10;
            visual::Splitter("##SplitterHeight", false, 4.0f, &m_menu_panel_height, &upMenu, MINIMUM_SPLITTER_WIDTH, MINIMUM_SPLITTER_WIDTH);

            ImGui::BeginChild("Info", ImVec2(m_menu_panel_width, m_menu_panel_height), false);

                ImGui::BeginTabBar("calibtab");

                if (ImGui::BeginTabItem("View")) {
                    drawMenuView();
                    ImGui::EndTabItem();
                }

                if (ImGui::BeginTabItem("Calib")) {
                    drawMenuCalib();
                    ImGui::EndTabItem();
                }


                ImGui::EndTabBar();

            ImGui::EndChild();


            ImGui::BeginChild("GLGlobalCamera", ImVec2(m_menu_panel_width, upMenu), false);
                if (ImGui::Button("Reset View"))
                    resetMiniCamera();
                ImGui::Separator();

                ImVec2 screenSizeMini = ImGui::GetContentRegionAvail();
                if (CanUseGlExtension( "GL_ARB_vertex_buffer_object" )) {
                    doDrawMiniGl(screenSizeMini);

                    ImTextureID id = (ImTextureID) ((long)m_miniFrameTexture); // first cast as long to avoid warning
                    ImGui::Image(id, screenSizeMini, ImVec2(0, 1), ImVec2(1, 0)); //Draw opengl texture
                }
            ImGui::EndChild();
        ImGui::EndChild();
        ImGui::SameLine();


        ImGui::BeginChild("OpenGL", ImVec2(rightMenu, 0));
            ImGui::BeginChild("Render",ImVec2(0,0),false,ImGuiWindowFlags_NoMove);
                ImVec2 screenSize = ImGui::GetContentRegionAvail();
                if (CanUseGlExtension( "GL_ARB_vertex_buffer_object" )) {
                    doDraw(screenSize);

                    ImTextureID id = (ImTextureID) ((long)m_frameTexture); // first cast as long to avoid warning
                    ImGui::Image(id, screenSize, ImVec2(0, 1), ImVec2(1, 0)); //Draw opengl texture
            }
            ImGui::EndChild();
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
        if (m_binding_click != -1) {
            m_select_calib[m_binding_click] = 0;
            m_select_2d[m_binding_click] = Vec2d(x-m_menu_panel_width,y);
            doBinding();
            return;
        }


        m_x = x;
        m_y = y;

        if (x>m_menu_panel_width) {
            m_rcam_mouse_click = m_rcam_mouse;
            m_camera_mode = 1;
        } else if (y>m_menu_panel_height) {
            m_mini_cam_clicked_position = m_mini_cam_position;
            m_mini_cam_clicked_orientation = m_mini_cam_orientation;
            m_camera_mode = 3;
        }
    }

    void wheelEvent(int x, int y,double delta) {
        if (x>m_menu_panel_width) {
//            m_camera_mode = 0;
            zoomCamera(delta * 50);
        } else if (y>m_menu_panel_height) {
            zoomMiniCamera(delta * 50);
        }
    }

    void mouseRightPressed(int x, int y) {
        m_x = x;
        m_y = y;

        if (x>m_menu_panel_width) {
            m_rcam_mouse_click = m_rcam_mouse;
            m_camera_mode = 2;
        } else if (y>m_menu_panel_height) {
            m_mini_cam_clicked_position = m_mini_cam_position;
            m_mini_cam_clicked_orientation = m_mini_cam_orientation;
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
            m_rcam_mouse[0] = m_rcam_mouse_click[0] + dx;
            m_rcam_mouse[1] = m_rcam_mouse_click[1] + dy;
            rebuild_position();
        } else if (m_camera_mode == 2) {
            m_rcam_mouse[2] = m_rcam_mouse_click[2] + dx;
            rebuild_position();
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
        m_rcam_dist += dy*simulation_size*0.001;
        if (m_rcam_dist<0.0001) m_rcam_dist = 0.0001;
        rebuild_position();
//        m_rcam_dist = 0;
    }


    virtual void rotateMiniCamera(int dx, int dy) {
        Vector3 Z = m_mini_cam_clicked_orientation.rotate(Vector3(0, 0, 1));
        Quat qx = Quat(Vector3(0, 1, 0), dx * -0.002);
        Quat qy = Quat(Vector3(1, 0, 0), dy * -0.002);

        m_mini_cam_orientation = m_mini_cam_clicked_orientation * qx * qy;
        Vector3 newZ = m_mini_cam_orientation.rotate(Vector3(0, 0, 1));

        double simulation_size = m_bbox.norm();
        m_mini_cam_position = m_mini_cam_clicked_position - Z*simulation_size*0.5 + newZ*simulation_size*0.5;
    }

    virtual void translateMiniCamera(int dx, int dy) {
        double simulation_size = m_bbox.norm();

        Vector3 X = m_mini_cam_clicked_orientation.rotate(Vector3(1, 0, 0)) * 0.001 * simulation_size;
        Vector3 Y = m_mini_cam_clicked_orientation.rotate(Vector3(0, 1, 0)) * 0.001 * simulation_size;

        m_mini_cam_position = m_mini_cam_clicked_position - X * dx + Y * dy;
    }

    virtual void zoomMiniCamera(int dy) {
        double simulation_size = m_bbox.norm();

        Vector3 Z = m_mini_cam_orientation.rotate(Vector3(0, 0, -1));

        m_mini_cam_position = m_mini_cam_position + Z*dy*simulation_size*0.0002;
    }

    void resetMiniCamera() {
        auto bbox = m_bbox;

        const image::ProjectionMatrixData & P = m_projection_matrix->getValue();
        Vec3d pcam;
        Matrix3 rcam;
        Matrix3 k;
        P.decompose(pcam,rcam,k);
        bbox.include(pcam);

        auto & pos = m_mini_cam_position;
        pos = Vector3(bbox.minBBoxPtr()[0] + bbox.maxBBoxPtr()[0],
                      bbox.minBBoxPtr()[1] + bbox.maxBBoxPtr()[1],
                      bbox.minBBoxPtr()[2] + bbox.maxBBoxPtr()[2]) * 0.5f  ;



        pos[2] = bbox.maxBBoxPtr()[2];
        pos.end();

        m_mini_cam_orientation = Quat::identity();
    }

    void rebuild_position() {
        Vec3d g;
        for (unsigned i=0;i<m_3d_pos->getValue().size();i++) {
            g += m_3d_pos->getValue()[i];
        }
        g*= 1.0 / m_3d_pos->getValue().size();

        auto & cam = m_extrinsic->beginEdit();
        cam.getOrientation() = Quat(Vec3d(1,0,0),m_rcam_mouse[0]*0.001) *
                               Quat(Vec3d(0,1,0),m_rcam_mouse[1]*0.001) *
                               Quat(Vec3d(0,0,1),m_rcam_mouse[2]*0.001);


        Vec3d z = cam.getOrientation().rotate(Vec3d(0,0,1));
        cam.getCenter() = z * m_rcam_dist;
        m_extrinsic->endEdit();
    }


private:
    unsigned m_textureImage;
    unsigned m_image_width;
    unsigned m_image_height;
    unsigned m_image_channel;
    unsigned m_image_nmodifs;

    GLuint m_frameBuff,m_frameTexture;
    GLuint m_miniFrameBuff,m_miniFrameTexture;
    GLuint m_imageTexture;

    ImVec2 m_viewportSize;
    ImVec2 m_mini_viewportSize;

    float m_menu_panel_width;
    float m_menu_panel_height;

    unsigned m_width;
    unsigned m_height;
    unsigned m_channel;
    unsigned m_nmodifs;
    core::DataNode<image::IntrinsicMatrixData>::SPtr m_intrinsicData;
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
    double m_rcam_dist;
    Vec3d m_rcam_mouse;
    Vec3d m_rcam_mouse_click;

    gl::BoundingBox m_bbox;

    std::vector<int> m_select_calib;
    std::vector<Vec2d> m_select_2d;

    Vec3d m_mini_cam_position;
    Quatd m_mini_cam_orientation;
    Vector3 m_mini_cam_clicked_position;
    Quat    m_mini_cam_clicked_orientation;

    int m_binding_click;
};


}
