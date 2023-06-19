#pragma once

#include "assist/core/model/TaskNode.h"
#include <assist/core/type/RigidTypes.h>
#include <assist/core/model/Base.h>
#include <assist/core/model/TaskPolicy.h>
#include <opencv2/calib3d.hpp>
#include <chrono>

#define THRESHOLD_TRANSLATION 0.01
#define THRESHOLD_ROTATION 0.1
#define DT 500

namespace assist::opencv::computeTransformation {

typedef enum {
    BUTTON,
    AUTOMATIC
}Calibration;

class computeTransformation : public core::TaskNode {
public:

    core::DataLinkIn<std::vector<double>> d_rotationBase;
    core::DataLinkIn<std::vector<double>> d_translationBase;
    core::DataLinkIn<int> d_numberOfDetectedCorners;
    core::DataLinkIn<std::vector<Rigid>>  d_poseTarget;
    core::DataLinkOut<std::vector<std::vector<double>>> d_transformationMatrix;

    core::Params<bool> d_computeTransfo;
    core::Params<bool> d_capturePosition;
    core::Params<bool> d_computeHandEye;

    unsigned int m_rigid;
    unsigned int m_numberOfCapture;

    bool m_init;

    bool m_initClock;
    std::chrono::steady_clock::time_point m_clockEnd;

    std::vector<std::vector<double>> m_rotationBaseVector;
    std::vector<std::vector<double>> m_translationBaseVector;
    std::vector<std::vector<double>> m_rotationTargetVector;
    std::vector<std::vector<double>> m_translationTargetVector;


    std::vector<std::vector<double>> m_lastCapturedPosition;
    std::vector<std::vector<double>> m_lastPosition;
    unsigned int m_numberOfPictures;

    Calibration m_calibrationType;

    computeTransformation()
        : d_rotationBase(initLink(&d_rotationBase, "rotationBase", "rotationBase"))
        , d_translationBase(initLink(&d_translationBase, "translationBase", "translationBase"))
        , d_numberOfDetectedCorners(initLink(&d_numberOfDetectedCorners, "numberOfDetectedCorners", "numberOfDetectedCorners"))
        , d_poseTarget(initLink(&d_poseTarget, "poseTarget", "poseTarget"))
        , d_transformationMatrix(initLink(&d_transformationMatrix, "transformationMatrix", "transformationMatrix"))
        , d_computeTransfo(initParams(&d_computeTransfo,false, "computeTransfo", "computeTransfo"))
        , d_capturePosition(initParams(&d_capturePosition,false, "capturePosition", "capturePosition"))
        , d_computeHandEye(initParams(&d_computeHandEye,false, "computeHandEye", "computeHandEye"))
        , m_rigid(0)
        , m_numberOfCapture(0)
        , m_init(0)
        , m_initClock(false)
        , m_numberOfPictures(0)
    {

		installTask(std::bind(&computeTransformation::execute,this))
<<<<<<< HEAD
                .addRequirements<core::TaskRequirement_Connected>({&d_rotationBase,&d_translationBase})
                .addInputs<core::TaskInput_OnEvent<core::TaskEvent_Modification> >({&d_rotationBase,&d_translationBase})
				.addInputs<core::TaskInput_OnValidation >();
=======
				.addRequirements<core::TaskRequirement_Connected>({&d_rotationBase,&d_translationBase})
				.addInputs<core::TaskInput_OnEvent<core::TaskEvent_Modification> >({&d_rotationBase,&d_translationBase})
				.addInputs<core::TaskInput_OnTaskValidation >();
>>>>>>> 03e0290fedeb4f69b5d9c43109a6380e45e8045d

        d_computeHandEye.addCallback([=](){
            this->CalibrateHandEye();
         });


        m_lastCapturedPosition = {{0,0,0},{0,0,0}};
        m_lastPosition = {{0,0,0},{0,0,0}};
        m_calibrationType = Calibration::AUTOMATIC;

    }

    void execute(){

        if (d_computeTransfo.getValue()) {

            switch(m_calibrationType)
            {

            /// compute calibration with button
            case BUTTON:
            {

            if (d_capturePosition.getValue()){

                m_rotationBaseVector.push_back(d_rotationBase.getValue());
                m_translationBaseVector.push_back(d_translationBase.getValue());
                std::vector<double> rot,trans;
                RigidToVector(d_poseTarget.getValue(), rot, trans);
                m_rotationTargetVector.push_back(rot);
                m_translationTargetVector.push_back(trans);
            }
            }


            /// compute calibration automatically
            case AUTOMATIC:
            {
            std::vector<double> roundRotation = TroncVec(d_rotationBase.getValue(),3);
            std::vector<double> roundTranslation = TroncVec(d_translationBase.getValue(),3);
            if (!m_init){
                m_lastCapturedPosition[0] = roundRotation;
                m_lastCapturedPosition[1] = roundTranslation;
                m_lastPosition = m_lastCapturedPosition;
                m_init = true;
            }

            else {

                if (!m_initClock){
                    m_clockEnd = std::chrono::steady_clock::now() + std::chrono::milliseconds(DT);
                    m_initClock = true;
                }

                if (std::chrono::steady_clock::now() < m_clockEnd && (d_numberOfDetectedCorners.getValue() == 36)) {

                    bool isEqual = false;
                    for (int i=0; i<3;i++) {
                        if (roundRotation[i] == m_lastPosition[0][i] && roundTranslation[i] == m_lastPosition[1][i])
                            isEqual = true;

                        if (isEqual) {
                            for (int i=0; i<roundRotation.size();i++){

                                if ((roundRotation[i] - m_lastCapturedPosition[0][i] >= THRESHOLD_ROTATION) ||
                                    (roundTranslation[i] - m_lastCapturedPosition[1][i] >= THRESHOLD_TRANSLATION)) {
                                        m_numberOfPictures+=1;
                                        std::cout << "NumberOfPictures: " << m_numberOfPictures << std::endl;
                                        m_lastCapturedPosition[0] = roundRotation;
                                        m_lastCapturedPosition[1] = roundTranslation;
                                        m_rotationBaseVector.push_back(roundRotation);
                                        m_translationBaseVector.push_back(roundTranslation);
                                        std::vector<double> rot,trans;
                                        RigidToVector(d_poseTarget.getValue(), rot, trans);
                                        m_rotationTargetVector.push_back(rot);
                                        m_translationTargetVector.push_back(trans);
                                        }

                                }

                            }
                            else
                                m_lastPosition = {roundRotation,roundTranslation};
                    }
                }

                else
                    m_initClock = false;

            }
            }
        }
        }

    }

    void CalibrateHandEye(){
        if (!m_rotationBaseVector.empty()) {
            std::cout << "Compute hand eye..." << std::endl;
            cv::Mat rot,trans;
            std::vector<cv::Mat> baseRotation = StdToMat(m_rotationBaseVector);
            std::vector<cv::Mat> baseTranslation= StdToMat(m_translationBaseVector);
            std::vector<cv::Mat> targetRotation= StdToMat(m_rotationTargetVector);
            std::vector<cv::Mat> targetTranslation = StdToMat(m_translationTargetVector);
            cv::calibrateHandEye(baseRotation,baseTranslation,targetRotation,targetTranslation,rot,trans);
            std::vector<std::vector<double>> transformation = CreateHomogeneousMatrix(rot,trans);
            d_transformationMatrix.setValue(transformation);
            std::cout << "...done" << std::endl;


        }
    }

    std::vector<cv::Mat> StdToMat(std::vector<std::vector<double>>& v){
        int numberVectors = v.size();
        std::vector<cv::Mat> result;
        for (int i=0; i<numberVectors;i++){
            std::vector<double> vec = v[i];
            cv::Mat mat(3,1,CV_64F);
            for (int j=0;j<3;j++){
                mat.at<double>(j,0) = vec[j];
            }
            result.push_back(mat);
        }
        return result;
    }

//    std::vector<std::vector<double>> MatToStd(cv::Mat m){
//        int l = m.rows;
//        int c = m.cols;
//        std::vector<std::vector<double>> result;
//        for (int i=0; i<l;i++){
//            std::vector<double> ligne;
//            for (int j=0; j<c; j++){
//                ligne.push_back(m.at<double>(i,j));
//            }
//            result.push_back(ligne);
//        }
//        return result;
//    }

    std::vector<std::vector<double>> CreateHomogeneousMatrix(cv::Mat rot, cv::Mat trans){
        std::vector<std::vector<double>> result;
        for (int ligne=0; ligne<3; ligne++) {
            std::vector<double> l = std::vector{rot.at<double>(ligne,0),
                                                    rot.at<double>(ligne,1),
                                                    rot.at<double>(ligne,2),
                                                    trans.at<double>(ligne,0)};
            result.push_back(l);
            }
        result.push_back(std::vector<double>{0,0,0,1});
        return result;
    }




    void RigidToVector(const std::vector<Rigid> r, std::vector<double>& rotation, std::vector<double>& translation) {

        translation = std::vector{r[m_rigid][0], r[m_rigid][1], r[m_rigid][2]};

        double q0 = r[m_rigid][3];
        double q1 = r[m_rigid][4];
        double q2 = r[m_rigid][5];
        double q3 = r[m_rigid][6];
        double theta = 2*std::acos(q0);

        if (theta != 0)

            rotation = std::vector{q1/sin(theta/2),q2/sin(theta/2), q3/sin(theta/2)};
        else
            rotation = std::vector{1.0,0.0,0.0};
    }

    std::vector<double> TroncVec(std::vector<double> vec, int numberDecimal) {
        int size = vec.size();
        std::vector<double> result;
        result.resize(size);
        for (int i=0; i<size;i++) {
            result[i] = (int)(vec[i] * pow(10,numberDecimal)) * pow(10,-numberDecimal);
        }
        return result;
    }

    std::vector<std::vector<double>> TroncVec(std::vector<std::vector<double>> vec, int numberDecimal) {
        int numberVec = vec.size();
        std::vector<std::vector<double>> result;
        for (int i=0; i<numberVec; i++) {
            std::vector<double> tronc = TroncVec(vec[i],numberDecimal);
            result.push_back(tronc);
        }
        return result;
    }

};



}
