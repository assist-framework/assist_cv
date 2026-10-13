#pragma once

#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/core/model/Base.h>
#include <assist/core/type/RigidTypes.h>
#include <opencv2/calib3d.hpp>
#include <chrono>
#include <vector>
#include <cmath>
#include <iostream>

#define THRESHOLD_TRANSLATION 0.01
#define THRESHOLD_ROTATION 0.1
#define DT 500

namespace assist::opencv::computeTransformation {

typedef enum {
    BUTTON,
    AUTOMATIC
} Calibration;

class ComputeTransformation : public core::SimpleTaskNode
                            , public core::TaskRequirement_Connected
                            , public core::TaskInput_OnModification
                            , public core::TaskInput_OnTaskValidation {
public:
    static const char* getDescription() {
        return "Compute a rigid transformation from captured base and target poses for calibration.";
    }

    core::DataLinkIn<std::vector<double>> d_rotationBase;
    core::DataLinkIn<std::vector<double>> d_translationBase;
    core::DataLinkIn<int> d_numberOfDetectedCorners;
    core::DataLinkIn<std::vector<Rigid>> d_poseTarget;
    core::DataLinkOut<std::vector<std::vector<double>>> d_transformationMatrix;

    core::Params<bool> d_computeTransfo;
    core::Params<bool> d_capturePosition;
    core::Params<bool> d_computeHandEye;

    unsigned int m_rigid = 0;
    unsigned int m_numberOfCapture = 0;
    bool m_init = false;
    bool m_initClock = false;
    std::chrono::steady_clock::time_point m_clockEnd;

    std::vector<std::vector<double>> m_rotationBaseVector;
    std::vector<std::vector<double>> m_translationBaseVector;
    std::vector<std::vector<double>> m_rotationTargetVector;
    std::vector<std::vector<double>> m_translationTargetVector;
    std::vector<std::vector<double>> m_lastCapturedPosition = {{0,0,0},{0,0,0}};
    std::vector<std::vector<double>> m_lastPosition = {{0,0,0},{0,0,0}};
    unsigned int m_numberOfPictures = 0;
    Calibration m_calibrationType = Calibration::AUTOMATIC;

    ComputeTransformation()
        : d_rotationBase(_init("rotationBase", "Base rotation vector for calibration"))
        , d_translationBase(_init("translationBase", "Base translation vector for calibration"))
        , d_numberOfDetectedCorners(_init("numberOfDetectedCorners", "Number of corners detected in current frame"))
        , d_poseTarget(_init("poseTarget", "Target poses for calibration"))
        , d_transformationMatrix(_init("transformationMatrix", "Output homogeneous transformation matrix"))
        , d_computeTransfo(_init(false, "computeTransfo", "Enable transform estimation from captured poses"))
        , d_capturePosition(_init(false, "capturePosition", "Capture the current pose as a calibration sample"))
        , d_computeHandEye(_init(false, "computeHandEye", "Trigger hand-eye calibration computation"))
    {
        addRequirementsConnected({&d_rotationBase, &d_translationBase});
        addInputModification({&d_rotationBase, &d_translationBase});

        d_computeHandEye.add_callback([this]() { this->CalibrateHandEye(); });
    }

    //-----------------------------------------------------------------
    // Initialisation
    //-----------------------------------------------------------------
    void init() override {
        m_init = false;
        m_initClock = false;
        m_numberOfPictures = 0;
    }

protected:
    //-----------------------------------------------------------------
    // Exécuté à chaque modification des inputs
    //-----------------------------------------------------------------
    void on_modification(core::TaskEvent_Modification *) override {
        if (!d_computeTransfo.getValue())
            return;

        switch(m_calibrationType) {
            case BUTTON:
                if (d_capturePosition.getValue()) {
                    m_rotationBaseVector.push_back(d_rotationBase.getValue());
                    m_translationBaseVector.push_back(d_translationBase.getValue());
                    std::vector<double> rot, trans;
                    RigidToVector(d_poseTarget.getValue(), rot, trans);
                    m_rotationTargetVector.push_back(rot);
                    m_translationTargetVector.push_back(trans);
                }
                break;

            case AUTOMATIC: {
                std::vector<double> roundRotation = TroncVec(d_rotationBase.getValue(), 3);
                std::vector<double> roundTranslation = TroncVec(d_translationBase.getValue(), 3);
                if (!m_init) {
                    m_lastCapturedPosition[0] = roundRotation;
                    m_lastCapturedPosition[1] = roundTranslation;
                    m_lastPosition = m_lastCapturedPosition;
                    m_init = true;
                } else {
                    if (!m_initClock) {
                        m_clockEnd = std::chrono::steady_clock::now() + std::chrono::milliseconds(DT);
                        m_initClock = true;
                    }
                    if (std::chrono::steady_clock::now() < m_clockEnd && d_numberOfDetectedCorners.getValue() == 36) {
                        bool isEqual = false;
                        for (int i=0; i<3;i++) {
                            if (roundRotation[i] == m_lastPosition[0][i] && roundTranslation[i] == m_lastPosition[1][i])
                                isEqual = true;
                        }
                        if (isEqual) {
                            for (unsigned i=0; i<roundRotation.size(); i++){
                                if ((roundRotation[i] - m_lastCapturedPosition[0][i] >= THRESHOLD_ROTATION) ||
                                    (roundTranslation[i] - m_lastCapturedPosition[1][i] >= THRESHOLD_TRANSLATION)) {
                                    m_numberOfPictures += 1;
                                    m_lastCapturedPosition[0] = roundRotation;
                                    m_lastCapturedPosition[1] = roundTranslation;
                                    m_rotationBaseVector.push_back(roundRotation);
                                    m_translationBaseVector.push_back(roundTranslation);
                                    std::vector<double> rot, trans;
                                    RigidToVector(d_poseTarget.getValue(), rot, trans);
                                    m_rotationTargetVector.push_back(rot);
                                    m_translationTargetVector.push_back(trans);
                                }
                            }
                        } else {
                            m_lastPosition = {roundRotation, roundTranslation};
                        }
                    } else {
                        m_initClock = false;
                    }
                }
                break;
            }
        }
    }

    //-----------------------------------------------------------------
    // Validation = même comportement que on_modification
    //-----------------------------------------------------------------
    void on_validation(core::TaskEvent_TaskValidation *) override {
        on_modification(nullptr);
    }

    //-----------------------------------------------------------------
    // Méthodes utilitaires
    //-----------------------------------------------------------------
    void CalibrateHandEye() {
        if (!m_rotationBaseVector.empty()) {
            cv::Mat rot, trans;
            std::vector<cv::Mat> baseRotation = StdToMat(m_rotationBaseVector);
            std::vector<cv::Mat> baseTranslation = StdToMat(m_translationBaseVector);
            std::vector<cv::Mat> targetRotation = StdToMat(m_rotationTargetVector);
            std::vector<cv::Mat> targetTranslation = StdToMat(m_translationTargetVector);
            cv::calibrateHandEye(baseRotation, baseTranslation, targetRotation, targetTranslation, rot, trans);
            std::vector<std::vector<double>> transformation = CreateHomogeneousMatrix(rot, trans);
            d_transformationMatrix.setValue(transformation);
        }
    }

    std::vector<cv::Mat> StdToMat(std::vector<std::vector<double>>& v) {
        std::vector<cv::Mat> result;
        for (auto & vec : v) {
            cv::Mat mat(3,1,CV_64F);
            for (int j=0;j<3;j++) mat.at<double>(j,0) = vec[j];
            result.push_back(mat);
        }
        return result;
    }

    std::vector<std::vector<double>> CreateHomogeneousMatrix(cv::Mat rot, cv::Mat trans) {
        std::vector<std::vector<double>> result;
        for (int ligne=0; ligne<3; ligne++) {
            result.push_back({rot.at<double>(ligne,0), rot.at<double>(ligne,1), rot.at<double>(ligne,2), trans.at<double>(ligne,0)});
        }
        return result;
    }

    void RigidToVector(const std::vector<Rigid> r, std::vector<double>& rotation, std::vector<double>& translation) {
        translation = {r[m_rigid][0], r[m_rigid][1], r[m_rigid][2]};
        double q0 = r[m_rigid][3];
        double q1 = r[m_rigid][4];
        double q2 = r[m_rigid][5];
        double q3 = r[m_rigid][6];
        double theta = 2*std::acos(q0);
        if (theta != 0)
            rotation = {q1/std::sin(theta/2), q2/std::sin(theta/2), q3/std::sin(theta/2)};
        else
            rotation = {1.0,0.0,0.0};
    }

    std::vector<double> TroncVec(std::vector<double> vec, int numberDecimal) {
        std::vector<double> result(vec.size());
        for (size_t i=0;i<vec.size();i++) result[i] = (int)(vec[i] * std::pow(10,numberDecimal)) * std::pow(10,-numberDecimal);
        return result;
    }

    std::vector<std::vector<double>> TroncVec(std::vector<std::vector<double>> vec, int numberDecimal) {
        std::vector<std::vector<double>> result;
        for (auto & v : vec) result.push_back(TroncVec(v, numberDecimal));
        return result;
    }
};

} // namespace assist::opencv::computeTransformation
