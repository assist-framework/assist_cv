#include "HandEyeCalibration.h"
#include <assist/core/ObjectFactory.h>
#include <assist/core/type/FileName.h>
#include <fstream>
#include <sstream>
#include <iostream>
#include <cmath>
#include <string>

namespace assist::opencv::calibration {

namespace {
// Recorded poses must be real and synchronized; each row is
// tx ty tz qx qy qz qw, in the same coordinate units for both series.
bool readHandEyePoses(const std::string& path,
                      std::vector<cv::Mat>& rotations,
                      std::vector<cv::Mat>& translations,
                      std::string& error) {
    std::ifstream stream(path);
    if (!stream) {
        error = "missing recording: " + path;
        return false;
    }
    std::string line;
    unsigned number = 0;
    while (std::getline(stream, line)) {
        ++number;
        const auto pos = line.find_first_not_of(" \t\r\n");
        if (pos == std::string::npos || line[pos] == '#') continue;
        std::istringstream values(line);
        double tx,ty,tz,qx,qy,qz,qw;
        std::string extra;
        if (!(values >> tx >> ty >> tz >> qx >> qy >> qz >> qw) || (values >> extra)) {
            error = "invalid 7-component pose at " + path + ":" + std::to_string(number);
            return false;
        }
        if (!std::isfinite(tx) || !std::isfinite(ty) || !std::isfinite(tz) ||
            !std::isfinite(qx) || !std::isfinite(qy) || !std::isfinite(qz) || !std::isfinite(qw)) {
            error = "non-finite pose at " + path + ":" + std::to_string(number);
            return false;
        }
        const double norm = std::sqrt(qx*qx+qy*qy+qz*qz+qw*qw);
        if (norm < 1e-12) {
            error = "zero quaternion at " + path + ":" + std::to_string(number);
            return false;
        }
        const double x=qx/norm, y=qy/norm, z=qz/norm, w=qw/norm;
        rotations.push_back((cv::Mat_<double>(3,3) <<
            1-2*(y*y+z*z), 2*(x*y-z*w), 2*(x*z+y*w),
            2*(x*y+z*w), 1-2*(x*x+z*z), 2*(y*z-x*w),
            2*(x*z-y*w), 2*(y*z+x*w), 1-2*(x*x+y*y)));
        translations.push_back((cv::Mat_<double>(3,1) << tx,ty,tz));
    }
    return true;
}
} // namespace

// A real offline replacement for the missing OptiTrack/ArUco acquisition.
// This component reports absent inputs instead of fabricating a hand-eye pose.
class OpenCVRecordedHandEye final : public core::SimpleTaskNode,
                                    public core::TaskInput_OnModification,
                                    public core::TaskInput_OnTaskValidation {
public:
    core::Params<core::Filename> p_gripper2base;
    core::Params<core::Filename> p_target2camera;
    core::DataOut<std::vector<double>> d_cam2gripper;
    core::DataOut<int> d_sampleCount;

    OpenCVRecordedHandEye()
        : p_gripper2base(_init(core::Filename{}, "gripper2base", "Measured gripper-to-base poses: tx ty tz qx qy qz qw"))
        , p_target2camera(_init(core::Filename{}, "target2camera", "Synchronized target-to-camera poses in the same format"))
        , d_cam2gripper(_init(std::vector<double>{}, "cam2gripper", "Calibrated 4x4 row-major camera-to-gripper transformation"))
        , d_sampleCount(_init(0, "sampleCount", "Number of synchronized observations")) {
        addInputModification({&p_gripper2base, &p_target2camera});
    }
    ~OpenCVRecordedHandEye() override {
        auto& policy = get_modification_policy();
        policy.delInput(&p_gripper2base);
        policy.delInput(&p_target2camera);
    }
    void on_modification(core::TaskEvent_Modification*) override { execute(false); }
    void on_validation(core::TaskEvent_TaskValidation*) override { execute(true); }
    static const char* getDescription() {
        return "Daniilidis hand-eye calibration from real, synchronized recorded gripper and camera target poses";
    }
    void execute(bool reportErrors) {
        d_cam2gripper.setValue(std::vector<double>{});
        d_sampleCount.setValue(0);
        const auto& gripper = p_gripper2base.getValue();
        const auto& target = p_target2camera.getValue();
        if (gripper.empty() || target.empty()) {
            if (reportErrors)
                std::cerr << "[HANDEYE] original synchronized OptiTrack/ArUco recordings are missing" << std::endl;
            return;
        }
        std::vector<cv::Mat> Rg,tg,Rt,tt;
        std::string error;
        if (!readHandEyePoses(gripper.getFullPath(), Rg, tg, error) ||
            !readHandEyePoses(target.getFullPath(), Rt, tt, error)) {
            if (reportErrors) std::cerr << "[HANDEYE] " << error << std::endl;
            return;
        }
        if (Rg.size() != Rt.size() || Rg.size() < 3) {
            if (reportErrors)
                std::cerr << "[HANDEYE] need at least three synchronized, matched pose pairs; got "
                          << Rg.size() << " and " << Rt.size() << std::endl;
            return;
        }
        try {
            cv::Mat R,t;
            // Original method=4: Daniilidis dual-quaternion hand-eye calibration.
            cv::calibrateHandEye(Rg,tg,Rt,tt,R,t,cv::CALIB_HAND_EYE_DANIILIDIS);
            if (R.rows != 3 || R.cols != 3 || t.total() != 3 ||
                !cv::checkRange(R) || !cv::checkRange(t)) {
                if (reportErrors)
                    std::cerr << "[HANDEYE] invalid calibrated pose" << std::endl;
                return;
            }
            R.convertTo(R,CV_64F);
            t.convertTo(t,CV_64F);
            if (std::abs(cv::determinant(R)-1.0) > 1e-3) {
                if (reportErrors)
                    std::cerr << "[HANDEYE] non-rigid calibration rotation" << std::endl;
                return;
            }
            std::vector<double> pose;
            for (int row=0; row<3; ++row) {
                for (int col=0; col<3; ++col) pose.push_back(R.at<double>(row,col));
                pose.push_back(t.at<double>(row,0));
            }
            pose.insert(pose.end(),{0.0,0.0,0.0,1.0});
            d_cam2gripper.setValue(pose);
            d_sampleCount.setValue(static_cast<int>(Rg.size()));
            std::cout << "[HANDEYE] calibrated_samples=" << Rg.size()
                      << " method=Daniilidis mode=recorded" << std::endl;
        } catch (const cv::Exception& e) {
            if (reportErrors)
                std::cerr << "[HANDEYE] OpenCV calibration error: " << e.what() << std::endl;
        }
    }
};

int OpenCVRecordedHandEyeClass = core::ObjectFactory::RegisterObject()
.add<OpenCVRecordedHandEye>();

int HandEyeCalibrationClass = core::ObjectFactory::RegisterObject()
.add<HandEyeCalibration>();

}
