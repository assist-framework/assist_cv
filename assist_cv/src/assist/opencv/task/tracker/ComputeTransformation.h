#pragma once

#include "assist/core/model/TaskNode.h"
#include <assist/core/type/RigidTypes.h>
#include <assist/core/model/Base.h>
#include <assist/core/model/TaskPolicy.h>
#include <opencv2/calib3d.hpp>



namespace assist::opencv::computeTransformation {

class computeTransformation : public core::TaskNode {

public:
//    typedef core::Rigid<3,double> Rigid3dTypes;
//    typedef Rigid3dTypes::Coord Rigid;

    core::DataLinkIn<std::vector<double>> d_rotationBase;
    core::DataLinkIn<std::vector<double>> d_translationBase;
    core::DataLinkIn<std::vector<Rigid>>  d_poseTarget;
    core::DataLinkOut<std::vector<double>> d_rotationTransformation;
    core::DataLinkOut<std::vector<double>> d_translationTransformation;

    core::Params<bool> d_computeTransfo;
    core::Params<bool> d_capturePosition;

    unsigned int m_rigid;
    unsigned int m_numberOfCapture;

    std::vector<std::vector<double>> m_rotationBaseVector;
    std::vector<std::vector<double>> m_translationBaseVector;
    std::vector<std::vector<double>> m_rotationTargetVector;
    std::vector<std::vector<double>> m_translationTargetVector;

    computeTransformation()
        : d_rotationBase(initLink(&d_rotationBase, "rotationBase", "rotationBase"))
        , d_translationBase(initLink(&d_translationBase, "translationBase", "translationBase"))
        , d_poseTarget(initLink(&d_poseTarget, "poseTarget", "poseTarget"))
        , d_rotationTransformation(initLink(&d_rotationTransformation, "rotationTransformation", "rotationTransformation"))
        , d_translationTransformation(initLink(&d_translationTransformation, "translationTransformation", "translationTransformation"))
        , d_computeTransfo(initParams(&d_computeTransfo,false, "computeTransfo", "computeTransfo"))
        , d_capturePosition(initParams(&d_capturePosition,false, "capturePosition", "capturePosition"))
        , m_rigid(0)
        , m_numberOfCapture(0)
    {

        installTask({&d_rotationBase,&d_translationBase,&d_poseTarget}, std::bind(&computeTransformation::execute,this))
                .addPolicy<core::TaskPolicy_Required>(std::list<core::BaseLink*>{&d_rotationTransformation,&d_translationTransformation});
//        std::vector<double> rotationBase = d_rotationBase.getValue();
//        std::vector<double> translationBase = d_translationBase.getValue();
//        std::vector<double> poseTarget = RigidToVector(d_poseTarget.getValue());
    }

    void execute(){

        if (d_computeTransfo.getValue()){

            if (d_capturePosition.getValue()){

                m_rotationBaseVector.push_back(d_rotationBase.getValue());
                m_translationBaseVector.push_back(d_translationBase.getValue());
                std::vector<double> rot,trans;
                RigidToVector(d_poseTarget.getValue(), rot, trans);
                m_rotationTargetVector.push_back(rot);
                m_translationTargetVector.push_back(trans);
            }

            if ((!d_capturePosition.getValue()) && (!m_rotationBaseVector.empty())) {
                std::vector<double> rot,trans;
                cv::calibrateHandEye(m_rotationBaseVector,m_translationBaseVector,m_rotationTargetVector,m_translationTargetVector,rot,trans);
                d_rotationTransformation->setValue(rot);
                d_translationTransformation->setValue(trans);
                m_rotationBaseVector.clear();
                m_translationBaseVector.clear();
                m_rotationTargetVector.clear();
                m_translationTargetVector.clear();
                std::cout << "rot: " << std::endl;
                for (int i=0; i<rot.size(); i++)
                    std::cout << rot[i] << std::endl;
                std::cout << "trans: " << std::endl;
                for (int i=0; i<trans.size(); i++)
                    std::cout << trans[i] << std::endl;

            }
        }

    }

    void RigidToVector(const std::vector<Rigid> r, std::vector<double>& rotation, std::vector<double>& translation) {

        translation = std::vector{r[m_rigid][0], r[m_rigid][1], r[m_rigid][2]};

        double q0 = r[m_rigid][3];
        double q1 = r[m_rigid][4];
        double q2 = r[m_rigid][5];
        double q3 = r[m_rigid][6];
        double theta = 2*std::acos(q0);

        if (theta != 0)
            rotation = std::vector(q1/sin(theta/2),q2/sin(theta/2), q3/sin(theta/2));
        else
            rotation = std::vector(1,0,0);
    }

};



}
