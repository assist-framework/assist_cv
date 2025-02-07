#pragma once

#include <assist/core/type/RigidTypes.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/type/Vec.h>
#include <assist/core/type/Mat.h>

#include <opencv2/calib3d.hpp>
#include <assist/core/model/TaskPolicy.h>

namespace assist::opencv::calibration {

class HandEyeCalibration : public core::TaskNode {
public:

    core::DataLinkIn<std::vector<Rigid3d> > d_robotBase_endEffector;
    core::DataLinkIn<std::vector<Rigid3d> > d_opticalBase_marker;
    core::DataLinkOut<Rigid3d> d_outTransform;

    HandEyeCalibration()
    : d_robotBase_endEffector(initLink(&d_robotBase_endEffector, "robotBase_endEffector", "vector of Rigid from robot base to end effector samples"))
    , d_opticalBase_marker(initLink(&d_opticalBase_marker, "opticalBase_marker", "vector of Rigid from optical base to optical marker"))
    , d_outTransform(initLink(&d_outTransform, "outTransform", "output transform, the meaning is depending on calibration type"))
    {
        installTask("execute", std::bind(&HandEyeCalibration::execute,this,std::placeholders::_1))
        .addRequirements(core::TaskRequirement_Connected::create({&d_robotBase_endEffector,&d_opticalBase_marker,&d_outTransform}))
        .addInputs(core::TaskInput_OnModification::create({&d_robotBase_endEffector,&d_opticalBase_marker}))
        .addInputs(core::TaskInput_OnTaskValidation::create())
        ;
    }



    void execute(core::TaskEvent *)
    {
        if(d_robotBase_endEffector.getValue().size() == d_opticalBase_marker.getValue().size() && d_robotBase_endEffector.getValue().size() > 2)
        {
            cv::Mat rot,trans;
            std::vector<cv::Mat> R_robotBase_endEffector = RigidToRotMat(d_robotBase_endEffector.getValue());
            std::vector<cv::Mat> t_robotBase_endEffector = RigidToPosMat(d_robotBase_endEffector.getValue());
            std::vector<cv::Mat> R_opticalBase_marker = RigidToRotMat(d_opticalBase_marker.getValue(), true);
            std::vector<cv::Mat> t_opticalBase_marker = RigidToPosMat(d_opticalBase_marker.getValue(), true);
            cv::calibrateHandEye(R_robotBase_endEffector,t_robotBase_endEffector,R_opticalBase_marker,t_opticalBase_marker,rot,trans);
            d_outTransform.setValue(CvMatToRigid(rot,trans));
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




};  // HandEyeCalibration

}
