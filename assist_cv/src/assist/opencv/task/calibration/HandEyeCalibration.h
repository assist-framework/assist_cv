#pragma once

#include <assist/core/type/RigidTypes.h>
#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/core/type/Vec.h>
#include <assist/core/type/Mat.h>
#include <opencv2/calib3d.hpp>
#include <vector>

namespace assist::opencv::calibration {

class HandEyeCalibration : public core::SimpleTaskNode
                         , public core::TaskRequirement_Connected
                         , public core::TaskInput_OnModification
                         , public core::TaskInput_OnTaskValidation {
public:
    static const char* getDescription() {
        return "Estimate the rigid hand-eye transform from corresponding robot and optical tracking poses.";
    }

    core::DataLinkIn<std::vector<Rigid3d>> d_robotBase_endEffector;
    core::DataLinkIn<std::vector<Rigid3d>> d_opticalBase_marker;
    core::DataLinkOut<Rigid3d> d_outTransform;

    HandEyeCalibration()
        : d_robotBase_endEffector(_init("robotBase_endEffector", "Vector of Rigid transforms from robot base to end effector samples"))
        , d_opticalBase_marker(_init("opticalBase_marker", "Vector of Rigid transforms from optical base to optical marker"))
        , d_outTransform(_init("outTransform", "Output transform computed from calibration"))
    {
        addRequirementsConnected({&d_robotBase_endEffector, &d_opticalBase_marker, &d_outTransform});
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
        const auto & robot = d_robotBase_endEffector.getValue();
        const auto & optical = d_opticalBase_marker.getValue();
        if (robot.size() == optical.size() && robot.size() > 2) {
            cv::Mat rot, trans;
            std::vector<cv::Mat> R_robot = RigidToRotMat(robot);
            std::vector<cv::Mat> t_robot = RigidToPosMat(robot);
            std::vector<cv::Mat> R_optical = RigidToRotMat(optical, true);
            std::vector<cv::Mat> t_optical = RigidToPosMat(optical, true);
            cv::calibrateHandEye(R_robot, t_robot, R_optical, t_optical, rot, trans);
            d_outTransform.setValue(CvMatToRigid(rot, trans));
        }
    }
    std::vector<cv::Mat> RigidToPosMat(const std::vector<Rigid3d>& v, bool invert = false){
        std::vector<cv::Mat> result;
        int numberVectors = v.size();
        for (int i=0; i<numberVectors;i++){
            Rigid3d R = v[i];
            if(invert) R = Rigid3d(R.transform().inverted());
            cv::Mat mat(3,1,CV_64F);
            for (int j=0;j<3;j++){
                mat.at<double>(j,0) = R.getCenter()[j];
            }
            result.push_back(mat);
        }
        return result;
    }

    std::vector<cv::Mat> RigidToRotMat(const std::vector<Rigid3d>& v, bool invert = false){
        std::vector<cv::Mat> result;
        int numberVectors = v.size();
        for (int i=0; i<numberVectors;i++){
            Rigid3d R = v[i];
            if(invert) R = Rigid3d(R.transform().inverted());
            Vec3d rot = R.getOrientation().quatToRotationVector();
            cv::Mat mat(3,1,CV_64F);
            for (int j=0;j<3;j++){
                mat.at<double>(j,0) = rot[j];
            }
            result.push_back(mat);
        }
        return result;
    }

    Rigid3d CvMatToRigid(cv::Mat rot, cv::Mat trans){
        Vec3d result_trans;
        core::Mat<3,3,double> mat_rot;
        for (int line=0; line<3; line++) {
            for (int col=0; col<3; col++)
            {
                mat_rot[line][col] = rot.at<double>(line,col);
            }
            result_trans[line] = trans.at<double>(line,0);
        }
        Quat result_rot;
        result_rot.fromMatrix(mat_rot);
        return Rigid3d(result_trans,result_rot);
    }
};

} // namespace assist::opencv::calibration
