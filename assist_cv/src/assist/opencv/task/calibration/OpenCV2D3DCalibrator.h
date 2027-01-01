#pragma once

#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/core/type/FileName.h>
#include <assist/core/type/Mat.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/type/Vec.h>
#include <assist/opencv/data/OpenCVImageData.h>
#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>

namespace assist::opencv::calibration {

/**
 * \class OpenCV2D3DCalibrator
 * \brief Computes the extrinsic camera matrix from 3D-2D point correspondences using OpenCV's solvePnP.
 */
// Offline extrinsic calibration using recorded, explicitly matched 3D/2D
// observations. This is not an OptiTrack acquisition or hardware emulator.
// Replay the historical intrinsic calibration from real chessboard images.
// Previous camera parameters are preserved as an initial guess, but never
// published as a newly calibrated result when recordings are unavailable.
class OpenCVRecordedIntrinsicCalibration final : public core::SimpleTaskNode,
                                                  public core::TaskInput_OnModification,
                                                  public core::TaskInput_OnTaskValidation {
public:
    core::Params<core::Filename> p_imageDirectory;
    core::Params<int> p_patternWidth;
    core::Params<int> p_patternHeight;
    core::Params<double> p_squareSize;
    core::Params<Vec4d> p_intrinsicGuess;
    core::Params<std::vector<double>> p_distortionGuess;
    core::DataOut<std::vector<double>> d_cameraMatrix;
    core::DataOut<std::vector<double>> d_distortion;
    core::DataOut<int> d_usedViews;
    core::DataOut<double> d_reprojectionRms;

    OpenCVRecordedIntrinsicCalibration();
    ~OpenCVRecordedIntrinsicCalibration() override;
    // Scene construction and validation can occur before all @assist
    // parameters have been assigned. Only report missing observations once
    // the historical calibration configuration is fully initialized.
    bool isConfigured() const {
        return p_intrinsicGuess.getValue()[0] > 0.0 &&
               p_intrinsicGuess.getValue()[1] > 0.0 &&
               p_distortionGuess.getValue().size() >= 5;
    }
    void on_modification(core::TaskEvent_Modification*) override { execute(isConfigured()); }
    void on_validation(core::TaskEvent_TaskValidation*) override { execute(isConfigured()); }
    void execute(bool reportErrors);
    static const char* getDescription() {
        return "Calibrate camera intrinsics and distortion from multiple real recorded chessboard images, with reprojection diagnostics";
    }
};

// Headless replay of the real image and 3D landmarks used by the historical
// interactive projective point selector. A missing manual 2D selection file
// is a scientific-data warning, never an invitation to synthesize matches.
// Saved 2D selections may be supplied later as ordered x y pixel pairs.
class OpenCVRecordedPointSelection final : public core::SimpleTaskNode,
                                           public core::TaskInput_OnModification,
                                           public core::TaskInput_OnTaskValidation {
public:
    core::Params<core::Filename> p_imageFile;
    core::Params<core::Filename> p_positionsFile;
    core::Params<std::string> p_pointsFile;
    core::Params<Vec4d> p_intrinsic;
    core::Params<std::vector<double>> p_distortion;
    core::Params<std::vector<double>> p_priorExtrinsic;
    core::DataOut<OpenCVImageData> d_undistorted;
    core::DataOut<std::vector<Vec3d>> d_markers3D;
    core::DataOut<std::vector<Vec2d>> d_markers2D;
    core::DataOut<int> d_count3D;
    core::DataOut<int> d_count2D;
    core::DataOut<std::vector<double>> d_extrinsic3x4;
    core::DataOut<int> d_inliers;
    core::DataOut<double> d_reprojectionRms;

    OpenCVRecordedPointSelection();
    ~OpenCVRecordedPointSelection() override;
    // Validation may be dispatched while the scene's parameters are still
    // being assigned. Report missing original observations only after the
    // camera, input files and historical distortion model are configured.
    bool isConfigured() const {
        const auto intrinsic = p_intrinsic.getValue();
        const auto distortionSize = p_distortion.getValue().size();
        return !p_imageFile.getValue().empty() &&
               !p_positionsFile.getValue().empty() &&
               !p_pointsFile.getValue().empty() &&
               intrinsic[0] > 0.0 && intrinsic[1] > 0.0 &&
               (distortionSize == 4 || distortionSize == 5 ||
                distortionSize == 8 || distortionSize == 12 ||
                distortionSize == 14);
    }
    void on_modification(core::TaskEvent_Modification*) override { execute(isConfigured()); }
    void on_validation(core::TaskEvent_TaskValidation*) override { execute(isConfigured()); }
    void execute(bool reportErrors);
    static const char* getDescription() {
        return "Replay original image and 3D landmarks, undistort with historical camera parameters and calibrate only from genuine saved 2D selections";
    }
};

// Reconstruct an actual pinhole projection matrix from a recorded marker
// file (#Id X Y Z pixelX pixelY). Uses normalized homogeneous DLT, followed
// by OpenCV's RQ projection decomposition. No fabricated camera parameters.
class OpenCVRecordedCameraProjection final : public core::SimpleTaskNode,
                                             public core::TaskInput_OnModification,
                                             public core::TaskInput_OnTaskValidation {
public:
    core::Params<core::Filename> p_markerFile;
    core::Params<core::Filename> p_imageFile;
    core::DataOut<std::vector<Vec3d>> d_markers3D;
    core::DataOut<std::vector<Vec2d>> d_markers2D;
    core::DataOut<std::vector<double>> d_projection3x4;
    core::DataOut<std::vector<double>> d_intrinsic3x3;
    core::DataOut<std::vector<double>> d_extrinsic3x4;
    core::DataOut<Vec3d> d_cameraCenter;
    core::DataOut<double> d_verticalFovyDegrees;
    core::DataOut<double> d_reprojectionRms;
    core::DataOut<int> d_correspondenceCount;

    OpenCVRecordedCameraProjection();
    ~OpenCVRecordedCameraProjection() override;
    bool isConfigured() const {
        return !p_markerFile.getValue().empty() && !p_imageFile.getValue().empty();
    }
    void on_modification(core::TaskEvent_Modification*) override { execute(isConfigured()); }
    void on_validation(core::TaskEvent_TaskValidation*) override { execute(isConfigured()); }
    void execute(bool reportErrors);
    static const char* getDescription() {
        return "Compute camera projection, intrinsics, extrinsics, camera center and reprojection RMS from original 3D/2D marker correspondences";
    }
};

// Offline audit of a historical live OptiTrack marker-registration scene.
// Preserve its genuine static model, but do not invent tracked observations
// or a registration result when the interactive acquisition is unavailable.
class OpenCVOptiTrackCalibrationReference final : public core::SimpleTaskNode,
                                                  public core::TaskInput_OnModification,
                                                  public core::TaskInput_OnTaskValidation {
public:
    core::Params<std::vector<Vec3d>> p_referenceMarkers;
    core::DataLinkIn<std::vector<Vec3d>> d_trackedMarkers;
    core::DataOut<std::vector<Vec3d>> d_referenceModel;
    core::DataOut<int> d_referenceCount;
    core::DataOut<int> d_observedCount;
    core::DataOut<bool> d_registrationAvailable;

    OpenCVOptiTrackCalibrationReference();
    ~OpenCVOptiTrackCalibrationReference() override;
    void on_modification(core::TaskEvent_Modification*) override { execute(p_referenceMarkers.getValue().size() == 10); }
    void on_validation(core::TaskEvent_TaskValidation*) override { execute(p_referenceMarkers.getValue().size() == 10); }
    void execute(bool reportMissing);
    static const char* getDescription() {
        return "Preserve original OptiTrack reference model and report unrecorded interactive PCA registration without synthesizing observations";
    }
};

// Diagnose the original live network/camera calibration independently of
// its acquisition hardware. Never turn missing clicks into fictitious PnP.
class OpenCVNetworkRigidCalibrationStatus final : public core::SimpleTaskNode,
                                                  public core::TaskInput_OnModification,
                                                  public core::TaskInput_OnTaskValidation {
public:
    core::Params<std::string> p_historicalCalibrationDirectory;
    core::DataLinkIn<std::vector<Vec3d>> d_remoteMarkers;
    core::DataLinkIn<std::vector<Rigid3d>> d_remoteRigids;
    core::DataLinkIn<OpenCVImageData> d_cameraImage;
    core::DataOut<int> d_remoteMarkerCount;
    core::DataOut<int> d_remoteRigidCount;
    core::DataOut<bool> d_calibrationAvailable;
    OpenCVNetworkRigidCalibrationStatus();
    ~OpenCVNetworkRigidCalibrationStatus() override;
    void on_modification(core::TaskEvent_Modification*) override {
        execute(!p_historicalCalibrationDirectory.getValue().empty());
    }
    void on_validation(core::TaskEvent_TaskValidation*) override {
        execute(!p_historicalCalibrationDirectory.getValue().empty());
    }
    void execute(bool reportMissing);
    static const char* getDescription() {
        return "Audit received markers, rigid poses and real camera frames without fabricating chessboard or 2D/3D calibration";
    }
};

// Track status and the original OpenCVDefaultModelMatrix 800x600 projection
// convention independently of OptiTrack hardware. These intrinsics are an
// uncalibrated display default, not measured camera calibration parameters.
class OpenCVTrackedRigidViewStatus final : public core::SimpleTaskNode,
                                            public core::TaskInput_OnModification,
                                            public core::TaskInput_OnTaskValidation {
public:
    core::Params<int> p_width;
    core::Params<int> p_height;
    core::DataLinkIn<std::vector<Rigid3d>> d_trackedRigids;
    core::DataOut<Vec2u> d_resolution;
    core::DataOut<image::IntrinsicMatrixData> d_defaultIntrinsics;
    core::DataOut<int> d_trackedCount;
    core::DataOut<bool> d_trackingAvailable;

    OpenCVTrackedRigidViewStatus();
    ~OpenCVTrackedRigidViewStatus() override;
    void on_modification(core::TaskEvent_Modification*) override { execute(false); }
    void on_validation(core::TaskEvent_TaskValidation*) override { execute(true); }
    void execute(bool reportMissing);
    static const char* getDescription() {
        return "Preserve historical OpenGL view resolution and inspect actual OptiTrack tracking while distinguishing uncalibrated display intrinsics";
    }
};

// Native validation and intrinsic-projection adapter for streamrigid.scn.
// Resolution comes only from genuine camera frames; the preserved marker
// position is historical scene geometry, never a simulated tracked pose.
class OpenCVLiveTrackedViewStatus final : public core::SimpleTaskNode,
                                          public core::TaskInput_OnModification,
                                          public core::TaskInput_OnTaskValidation {
public:
    core::Params<Vec3d> p_staticMarkerPosition;
    core::Params<double> p_staticMarkerRadius;
    core::Params<Vec4d> p_staticMarkerColor;
    core::DataLinkIn<std::vector<Rigid3d>> d_trackedRigids;
    core::DataLinkIn<Vec2u> d_cameraResolution;
    core::DataLinkIn<OpenCVImageData> d_cameraImage;
    core::DataOut<image::IntrinsicMatrixData> d_defaultIntrinsics;
    core::DataOut<int> d_trackedRigidCount;
    core::DataOut<bool> d_liveViewReady;

    OpenCVLiveTrackedViewStatus();
    ~OpenCVLiveTrackedViewStatus() override;
    void on_modification(core::TaskEvent_Modification*) override { execute(false); }
    void on_validation(core::TaskEvent_TaskValidation*) override { execute(true); }
    void execute(bool reportMissing);
    static const char* getDescription() {
        return "Preserve native camera/OptiTrack view, original static marker and the resolution-dependent display model without synthesizing measurements";
    }
};

// Preserve the actual 3x4 projective calibration of test2.scn and decode
// only the original PNG, if it is available. No synthetic camera image or
// guessed resolution is produced when the file is missing.
class OpenCVHistoricalProjectivePNG final : public core::SimpleTaskNode,
                                             public core::TaskInput_OnModification,
                                             public core::TaskInput_OnTaskValidation {
public:
    core::Params<std::string> p_originalFilename;
    core::Params<image::ProjectionMatrixData> p_projection;
    core::Params<double> p_zNear;
    core::Params<double> p_zFar;
    core::DataOut<image::ProjectionMatrixData> d_projection;
    core::DataOut<OpenCVImageData> d_image;
    core::DataOut<Vec2u> d_resolution;
    core::DataOut<bool> d_imageAvailable;

    OpenCVHistoricalProjectivePNG();
    ~OpenCVHistoricalProjectivePNG() override;
    void on_modification(core::TaskEvent_Modification*) override { execute(); }
    void on_validation(core::TaskEvent_TaskValidation*) override { execute(); }
    void execute();
    static const char* getDescription() {
        return "Preserve the historical 3x4 projection and read the original projective-calibration PNG when present; report missing acquisition otherwise";
    }
};

class OpenCVRecordedExtrinsicCalibration final : public core::SimpleTaskNode,
                                                  public core::TaskInput_OnModification,
                                                  public core::TaskInput_OnTaskValidation {
public:
    core::Params<std::vector<Vec3d>> p_markers3D;
    core::Params<std::vector<Vec2d>> p_markers2D;
    core::Params<Vec4d> p_intrinsic;
    core::Params<std::vector<double>> p_distortion;
    core::DataOut<std::vector<double>> d_extrinsic3x4;
    core::DataOut<int> d_inlierCount;
    core::DataOut<double> d_reprojectionRms;

    OpenCVRecordedExtrinsicCalibration();
    ~OpenCVRecordedExtrinsicCalibration() override;
    // During scene loading, parameters are assigned one at a time.
    // Do not report intermediate states as permanent calibration errors.
    void on_modification(core::TaskEvent_Modification*) override { execute(false); }
    void on_validation(core::TaskEvent_TaskValidation*) override { execute(true); }
    void execute(bool reportErrors = false);
    static const char* getDescription() {
        return "Offline camera extrinsics via RANSAC PnP from recorded 3D/2D correspondences, with error and inlier diagnostics";
    }
};

class OpenCV2D3DCalibrator : public core::SimpleTaskNode
                           , public core::TaskRequirement_Connected
                           , public core::TaskInput_OnModification
                           , public core::TaskInput_OnTaskValidation {
public:
    static const char* getDescription() {
        return "Estimate camera extrinsics from matched 3D landmarks, 2D image points and camera intrinsics.";
    }

    core::DataLinkIn<std::vector<Vec3d>> d_markers3d;
    core::DataLinkIn<std::vector<Vec2i>> d_markers2d;
    core::DataLinkIn<image::IntrinsicMatrixData> d_intrinsicMatrix;
    core::DataLinkOut<image::ExtrinsicMatrixData> d_extrinsicMatrix;

    OpenCV2D3DCalibrator()
        : d_markers3d(_init("markers3D", "3D points to match with 2D points"))
        , d_markers2d(_init("markers2D", "2D points corresponding to 3D points"))
        , d_intrinsicMatrix(_init("intrinsicMatrix", "Camera intrinsic matrix"))
        , d_extrinsicMatrix(_init("extrinsicMatrix", "Output extrinsic camera matrix"))
    {
        addRequirementsConnected({&d_markers3d, &d_markers2d, &d_intrinsicMatrix,
                                  &d_extrinsicMatrix});
    }

protected:
    void on_modification(core::TaskEvent_Modification *) override {
        execute();
    }

    void on_validation(core::TaskEvent_TaskValidation *) override {
        execute();
    }

private:
    void execute() {
        const auto & p3d = d_markers3d.getValue();
        const auto & p2d = d_markers2d.getValue();

        if (p3d.empty() || p2d.empty()) return;
        if (p3d.size() != p2d.size() || p2d.size() < 6) {
            std::cerr << "Cannot calibrate with different size of 2D/3D points" << std::endl;
            return;
        }

        calibrationOpenCV(p3d, p2d);
    }

    void calibrationOpenCV(const std::vector<Vector3> & p3d, const std::vector<Vec2i> & p2d) {
        std::vector<cv::Point3d> pos3d;
        std::vector<cv::Point2d> pos2d;

        unsigned nbpts = static_cast<unsigned>(std::min(p3d.size(), p2d.size()));
        if (nbpts == 0) return;
        if (d_intrinsicMatrix.getValue().getX0() == 0 || d_intrinsicMatrix.getValue().getY0() == 0) return;

        for (unsigned i = 0; i < nbpts; i++)
            pos3d.emplace_back(p3d[i][0], p3d[i][1], p3d[i][2]);

        for (unsigned i = 0; i < nbpts; i++)
            pos2d.emplace_back(p2d[i][0], p2d[i][1]);

        cv::Mat cvCameraMatrix = sofa2cv(d_intrinsicMatrix.getValue().getCameraMatrix());

        cv::Mat rvec, tvec;
        cv::solvePnP(pos3d, pos2d, cvCameraMatrix, cv::Mat::zeros(1, 4, CV_64F), rvec, tvec, false, cv::SOLVEPNP_EPNP);

        d_extrinsicMatrix.setValue(extrinsicsCV2GL(cvCameraMatrix, rvec, tvec));
    }
};

} // namespace assist::opencv::calibration
