#pragma once

#include <assist/core/model/nodes/SimpleTaskNode.h>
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
        addRequirementsConnected({&d_markers3d, &d_markers2d, &d_intrinsicMatrix});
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
        cv::solvePnP(pos3d, pos2d, cvCameraMatrix, cv::Mat(1, 4, CV_64F, 0.0), rvec, tvec, false, cv::SOLVEPNP_EPNP);

        d_extrinsicMatrix.setValue(extrinsicsCV2GL(cvCameraMatrix, rvec, tvec));
    }
};

} // namespace assist::opencv::calibration
