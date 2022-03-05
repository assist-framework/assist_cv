#pragma once

#include <sofa/core/visual/VisualParams.h>
#include <sofa/type/Mat.h>
#include <sofa/type/RigidTypes.h>
#include <opencvplugin/BaseOpenCVViewer.h>
#include <sofa/simulation/AnimateBeginEvent.h>

#include <Eigen/Eigen>
#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>

#if CV_MAJOR_VERSION >= 3
namespace cv {
template <typename T>
using vector = std::vector<T>;
}
#endif

namespace sofa {

namespace opencvplugin {

namespace utils {

class OpenCVHandEyeCalibration : public sofa::core::objectmodel::BaseObject {
   public:
    SOFA_CLASS(OpenCVHandEyeCalibration, sofa::core::objectmodel::BaseObject);

    typedef sofa::type::Vec3f Vec3f;
    typedef sofa::type::RGBAColor Vec4f;
    typedef sofa::type::Rigid3dTypes::Coord Rigid;

    Data<SchedulerData> d_acquisitionScheduler;
    Data<SchedulerData> d_calibrationScheduler;

    Data<int> d_method;

    Data<sofa::type::vector<PoseData>> d_target2camera;
    Data<sofa::type::vector<PoseData>> d_gripper2base;
    Data<sofa::type::vector<PoseData>> d_cam2gripper;

    Data<bool> d_inverseTarget2camera;
    Data<bool> d_inverseGripper2base;

    Data<bool> d_draw;
    Data<double> d_drawScale;

    Data<bool> d_drawGripper2Base;
    Data<bool> d_drawCamera2Base;
    Data<bool> d_drawTarget2Base;

    DataCallback c_acquisition;
    DataCallback c_calibrate;

    OpenCVHandEyeCalibration()
        : d_acquisitionScheduler(initData(&d_acquisitionScheduler, "acquisitionScheduler", "Link to acquisition scheduler"))
        , d_calibrationScheduler(initData(&d_calibrationScheduler, "calibrationScheduler", "Link to calibration scheduler"))
        , d_method(initData(&d_method, 0, "method", "HandEyeCalibration methods"))
        , d_target2camera(initData(&d_target2camera, "target2camera", "Target to camera pose"))
        , d_gripper2base(initData(&d_gripper2base, "gripper2base", "Grpper to base pose"))
        , d_cam2gripper(initData(&d_cam2gripper, "cam2gripper", "Output pose between camera and gripper"))
        , d_inverseTarget2camera(initData(&d_inverseTarget2camera, false, "inverseTarget2camera", "If true, inverse input gripper2base"))
        , d_inverseGripper2base(initData(&d_inverseGripper2base, false, "inverseGripper2base", "If true, inverse input gripper2base"))
        , d_draw(initData(&d_draw, false, "draw", "If true, draws registered positions into SOFA's 3D space"))
        , d_drawScale(initData(&d_drawScale, 0.01, "drawScale", "Scale to draw trajectory frames"))
        , d_drawGripper2Base(initData(&d_drawGripper2Base, true, "drawGripper2Base", "If true, draws drawGripper2Base registered positions into SOFA's 3D space"))
        , d_drawCamera2Base(initData(&d_drawCamera2Base, true, "drawCamera2Base", "If true, draws drawCamera2Base registered positions into SOFA's 3D space"))
        , d_drawTarget2Base(initData(&d_drawTarget2Base, true, "drawTarget2Base", "If true, draws drawTarget2Base registered positions into SOFA's 3D space")) {
        c_acquisition.addInputs({&d_acquisitionScheduler});
        c_acquisition.addCallback(std::bind(&OpenCVHandEyeCalibration::acquire, this));

        c_calibrate.addInputs({&d_calibrationScheduler});
        c_calibrate.addCallback(std::bind(&OpenCVHandEyeCalibration::calibrate, this));
    }

    void init() {}

    void acquire() {
        const sofa::type::vector<PoseData>& vec_target2camera = d_target2camera.getValue();
        const sofa::type::vector<PoseData>& vec_gripper2base  = d_gripper2base.getValue();
        if (vec_target2camera.size() != 1 || vec_target2camera.size() != 1) return;

        PoseData target2camera = vec_target2camera[0];
        PoseData gripper2base  = vec_gripper2base[0];

        // If either input is undefined, return
        if (!target2camera.isDefined() || !gripper2base.isDefined()) return;

        /** Inverse if requested */
        target2camera = d_inverseTarget2camera.getValue() ? target2camera.inverse() : target2camera;
        gripper2base  = d_inverseGripper2base.getValue() ? gripper2base.inverse() : gripper2base;

        /** Update buffers */
        m_target2cameraRotations.push_back(target2camera.getRotationMatrix());
        m_target2cameraTranslations.push_back(target2camera.getTranslation());
        m_gripper2baseRotations.push_back(gripper2base.getRotationMatrix());
        m_gripper2baseTranslations.push_back(gripper2base.getTranslation());
    }

    void calibrate() {
        if (m_gripper2baseRotations.size() < 3 || m_target2cameraRotations.size() < 3) return;
        cv::Mat cam2gripperRotation, cam2gripperTranslation;
        // clang-format off
        calibrateHandEye(m_gripper2baseRotations, m_gripper2baseTranslations, 
                         m_target2cameraRotations, m_target2cameraTranslations, 
                         cam2gripperRotation, cam2gripperTranslation,
                         static_cast<cv::HandEyeCalibrationMethod>(d_method.getValue()));
        // clang-format on
        sofa::type::vector<PoseData> out;
        out.push_back(PoseData(cam2gripperRotation, cam2gripperTranslation));
        d_cam2gripper.setValue(out);

        std::cout << "Calibration inputs\n"
                  << "\n gripper2base :" << std::endl;
        for (size_t i = 0; i < m_target2cameraTranslations.size(); i++) {
            PoseData gripper2base(m_gripper2baseRotations[i], m_gripper2baseTranslations[i]);
            std::cout << gripper2base.getTransformMatrix() << std::endl;
        }
        std::cout << "\n target2camera: :" << std::endl;
        for (size_t i = 0; i < m_target2cameraTranslations.size(); i++) {
            PoseData target2camera(m_target2cameraRotations[i], m_target2cameraTranslations[i]);
            std::cout << target2camera.getTransformMatrix() << std::endl;
        }
    }

    void draw(const core::visual::VisualParams* vparams) {
        if (!d_draw.getValue()) return;
#ifdef NOT_COMPILING
        for (size_t i = 0; i < m_gripper2baseRotations.size(); i++) {
            PoseData gripper2base(m_gripper2baseRotations[i], m_gripper2baseTranslations[i]);
            Rigid r_gripper2base = gripper2base.getRigidPose();
            if (d_drawGripper2Base.getValue())
                vparams->drawTool()->drawFrame(r_gripper2base.getCenter(), r_gripper2base.getOrientation(), Vec3f(d_drawScale.getValue(), d_drawScale.getValue(), d_drawScale.getValue()));

            // if uncalibrated, we still cannot plot the remaining poses
            if (d_cam2gripper.getValue().size() == 0) continue;
            const PoseData& cam2gripper = d_cam2gripper.getValue()[0];
            Rigid r_cam2gripper         = cam2gripper.getRigidPose();

            // Camera to base
            Rigid r_cam2base = r_cam2gripper + r_gripper2base;
            if (d_drawCamera2Base.getValue())
                vparams->drawTool()->drawFrame(r_cam2base.getCenter(), r_cam2base.getOrientation(), Vec3f(d_drawScale.getValue(), d_drawScale.getValue(), d_drawScale.getValue()));

            // Target to base
            PoseData target2cam(m_gripper2baseRotations[i], m_gripper2baseTranslations[i]);
            Rigid r_target2cam  = target2cam.getRigidPose();
            Rigid r_target2base = r_target2cam + r_cam2gripper + r_gripper2base;
            if (d_drawTarget2Base.getValue())
                vparams->drawTool()->drawFrame(r_target2base.getCenter(), r_target2base.getOrientation(), Vec3f(2 * d_drawScale.getValue(), 2 * d_drawScale.getValue(), 2 * d_drawScale.getValue()));
        }
#endif
    }

   private:
    // target -> camera
    std::vector<cv::Mat> m_target2cameraRotations;
    std::vector<cv::Mat> m_target2cameraTranslations;
    // Gripper -> base
    std::vector<cv::Mat> m_gripper2baseRotations;
    std::vector<cv::Mat> m_gripper2baseTranslations;
    // Constant vectors of chessboard parameters
    std::vector<cv::Point3f> m_chessboard_pts;
    cv::Size m_chessboard_dims;
};

}  // namespace utils

}  // namespace opencvplugin

}  // namespace sofa
