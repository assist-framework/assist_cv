#pragma once

#include <opencv2/core/version.hpp>

#if CV_VERSION_MAJOR > 4 || (CV_VERSION_MAJOR == 4 && CV_VERSION_MINOR >= 7)
#include <opencv2/objdetect/aruco_detector.hpp>
#include <opencv2/objdetect/charuco_detector.hpp>
#else
#include <opencv2/aruco/charuco.hpp>
#endif

#include <opencv2/calib3d.hpp>
#include <opencv2/core/types.hpp>
#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/image/data/ImageData.h>
#include <assist/image/data/ProjectionTypes.h>

#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>

#include <vector>
#include <iostream>

#include <assist/opencv/task/BaseOpenCVTracker.h>
#include <assist/opencv/task/BaseOpenCVStreamer.h>

namespace assist::opencv::aruco {

typedef enum { ARUCO, CHARUCO } Generate;
typedef enum { MANUAL, AUTOMATIC } Calibration;

class ArucoDetection : public core::SimpleTaskNode
                     , public core::TaskRequirement_Connected
                     , public core::TaskInput_OnModification
                     , public core::TaskInput_OnTaskValidation {
public:
    static const char* getDescription() {
        return "Detect ArUco and ChArUco markers in images and provide marker and board pose information.";
    }

    core::DataLinkIn<OpenCVImageData> d_inputImage;
    core::DataLinkIn<std::vector<Vector3>> d_drawCircleCoordinates;
    core::DataLinkIn<std::vector<std::vector<double>>> d_transformationMatrix;
    core::DataLinkOut<std::vector<double>> d_rotationBoard;
    core::DataLinkOut<std::vector<double>> d_translationBoard;
    core::DataLinkOut<int> d_numberOfDetectedCorners;

    core::Params<bool> m_drawMarkers;
    core::Params<bool> m_computeCalibration;
    core::Params<bool> m_takePicture;
    core::Params<int> m_idToTrack;
    core::Params<double> m_thresholdCharuco;

    cv::Mat m_cameraMatrix;
    Calibration m_calibType;
    cv::Mat m_distCoeffs;
    cv::Ptr<cv::aruco::Dictionary> m_dictionary;
    cv::Ptr<cv::aruco::CharucoBoard> m_charucoBoard;
    std::vector<int> m_markerIds;
    std::vector<std::vector<cv::Point2f>> m_markerCorners;

    std::vector<cv::Point2f> m_lastCapturedPosition;
    std::vector<cv::Point2f> m_lastPosition;
    std::vector<std::vector<cv::Point2f>> m_charucoCornersCalibration;
    std::vector<std::vector<int>> m_charucoIdsCalibration;
    int m_numberOfPictureCalibration;
    bool m_initCalibration;

    ArucoDetection()
        : d_inputImage(_init("inputImage", "Input image for Aruco/Charuco detection"))
        , d_drawCircleCoordinates(_init("drawCircleCoordinates", "Coordinates for drawing circles on markers"))
        , d_transformationMatrix(_init("transformationMatrix", "Transformation matrix input"))
        , d_rotationBoard(_init("rotationBoard", "Rotation vector of detected board"))
        , d_translationBoard(_init("translationBoard", "Translation vector of detected board"))
        , d_numberOfDetectedCorners(_init("numberOfDetectedCorners", "Number of ChArUco corners detected in the current frame"))
        , m_drawMarkers(_init(false, "drawMarkers", "Enable drawing of detected markers"))
        , m_computeCalibration(_init(false, "computeCalibration", "Enable Charuco board calibration"))
        , m_takePicture(_init(false, "takePicture", "Take a picture for calibration"))
        , m_idToTrack(_init(23, "idToTrack", "ID of the marker to track"))
        , m_thresholdCharuco(_init(4.0, "thresholdCharuco", "ChArUco detection threshold in pixels"))
        , m_markerCorners(0)
        , m_lastCapturedPosition(0)
        , m_lastPosition(0)
        , m_numberOfPictureCalibration(0)
        , m_initCalibration(false)
    {
        addRequirementsConnected({&d_inputImage});
        addInputModification({&d_inputImage});

#if CV_VERSION_MAJOR > 4 || (CV_VERSION_MAJOR == 4 && CV_VERSION_MINOR >= 7)
        m_dictionary = cv::makePtr<cv::aruco::Dictionary>(
            cv::aruco::getPredefinedDictionary(cv::aruco::DICT_6X6_250));
        m_charucoBoard = cv::makePtr<cv::aruco::CharucoBoard>(
            cv::Size(7, 7),
            0.02f,
            0.01f,
            *m_dictionary
        );
        m_markerDetector = cv::makePtr<cv::aruco::ArucoDetector>(*m_dictionary);
        m_boardDetector = cv::makePtr<cv::aruco::CharucoDetector>(*m_charucoBoard);
#else
        m_dictionary = cv::aruco::getPredefinedDictionary(cv::aruco::DICT_6X6_250);
        m_charucoBoard = cv::aruco::CharucoBoard::create(
            7,
            7,
            0.02f,
            0.01f,
            m_dictionary
        );

#endif

        m_cameraMatrix = cv::Mat::eye(3,3,CV_64F);
        m_distCoeffs = cv::Mat::zeros(8,1,CV_64F);
        m_calibType = Calibration::MANUAL;
        setDefaultCameraParameters();
    }

protected:
    void on_modification(core::TaskEvent_Modification *) override {
        detectMarkers();
    }

    void on_validation(core::TaskEvent_TaskValidation *) override {
        detectMarkers();
    }

private:
#if CV_VERSION_MAJOR > 4 || (CV_VERSION_MAJOR == 4 && CV_VERSION_MINOR >= 7)
    cv::Ptr<cv::aruco::ArucoDetector> m_markerDetector;
    cv::Ptr<cv::aruco::CharucoDetector> m_boardDetector;
#endif

    void setDefaultCameraParameters() {
        m_cameraMatrix.at<double>(0,0) = 876.0;
        m_cameraMatrix.at<double>(0,1) = 0.0;
        m_cameraMatrix.at<double>(0,2) = 320.0;
        m_cameraMatrix.at<double>(1,0) = 0.0;
        m_cameraMatrix.at<double>(1,1) = 873.0;
        m_cameraMatrix.at<double>(1,2) = 240.0;
        m_cameraMatrix.at<double>(2,0) = 0.0;
        m_cameraMatrix.at<double>(2,1) = 0.0;
        m_cameraMatrix.at<double>(2,2) = 1.0;

        m_distCoeffs.at<double>(0,0) = -0.111744;
        m_distCoeffs.at<double>(0,1) = 1.505416;
        m_distCoeffs.at<double>(0,2) = -0.003552;
        m_distCoeffs.at<double>(0,3) = 0.005262;
        m_distCoeffs.at<double>(0,4) = -6.800295;
    }

    void detectMarkers() {
        if (!d_inputImage.isConnected() || d_inputImage.getValue().empty())
            return;

        const cv::Mat& image = d_inputImage.getValue().asCVMat();
#if CV_VERSION_MAJOR > 4 || (CV_VERSION_MAJOR == 4 && CV_VERSION_MINOR >= 7)
        m_markerDetector->detectMarkers(image, m_markerCorners, m_markerIds);
#else
        cv::aruco::detectMarkers(image, m_dictionary, m_markerCorners, m_markerIds);
#endif

        if (m_drawMarkers.getValue() && !m_markerIds.empty())
            cv::aruco::drawDetectedMarkers(image, m_markerCorners, m_markerIds);

        float markerLength = 0.0041f;
        cv::Mat objPoints(4, 1, CV_32FC3);
        objPoints.ptr<cv::Vec3f>(0)[0] = cv::Vec3f(-markerLength/2.f, markerLength/2.f, 0);
        objPoints.ptr<cv::Vec3f>(0)[1] = cv::Vec3f(markerLength/2.f, markerLength/2.f, 0);
        objPoints.ptr<cv::Vec3f>(0)[2] = cv::Vec3f(markerLength/2.f, -markerLength/2.f, 0);
        objPoints.ptr<cv::Vec3f>(0)[3] = cv::Vec3f(-markerLength/2.f, -markerLength/2.f, 0);

        for (size_t i = 0; i < m_markerIds.size(); i++) {
            if (m_markerIds[i] == m_idToTrack.getValue()) {
                std::vector<double> rvec, tvec;
                cv::solvePnP(objPoints, m_markerCorners[i], m_cameraMatrix, m_distCoeffs, rvec, tvec);
                cv::drawFrameAxes(image, m_cameraMatrix, m_distCoeffs, rvec, tvec, 0.005f);
            }
        }

        std::vector<cv::Point2f> charucoCorners;
        std::vector<int> charucoIds;
        if (!m_markerIds.empty()) {
#if CV_VERSION_MAJOR > 4 || (CV_VERSION_MAJOR == 4 && CV_VERSION_MINOR >= 7)
            m_boardDetector->detectBoard(image, charucoCorners, charucoIds, m_markerCorners, m_markerIds);
#else
            cv::aruco::interpolateCornersCharuco(m_markerCorners, m_markerIds, image, m_charucoBoard, charucoCorners, charucoIds);
#endif
            cv::aruco::drawDetectedCornersCharuco(image, charucoCorners, charucoIds, cv::Scalar(0, 0, 255));
            if (d_numberOfDetectedCorners.isConnected())
                d_numberOfDetectedCorners.setValue(charucoIds.size());

            std::vector<double> rvec, tvec;
#if CV_VERSION_MAJOR > 4 || (CV_VERSION_MAJOR == 4 && CV_VERSION_MINOR >= 7)
            bool valid = false;
            if (charucoIds.size() >= 4 && !m_charucoBoard->checkCharucoCornersCollinear(charucoIds)) {
                std::vector<cv::Point3f> boardPoints;
                std::vector<cv::Point2f> imagePoints;
                m_charucoBoard->matchImagePoints(charucoCorners, charucoIds, boardPoints, imagePoints);
                valid = cv::solvePnP(boardPoints, imagePoints, m_cameraMatrix, m_distCoeffs, rvec, tvec);
            }
#else
            bool valid = cv::aruco::estimatePoseCharucoBoard(charucoCorners, charucoIds, m_charucoBoard, m_cameraMatrix, m_distCoeffs, rvec, tvec);
#endif
            if (valid && d_rotationBoard.isConnected() && d_translationBoard.isConnected()) {
                d_rotationBoard.setValue(rvec);
                d_translationBoard.setValue(tvec);
            }

            if (m_computeCalibration.getValue()) handleCalibration(charucoCorners, charucoIds);
        }
    }

    void handleCalibration(const std::vector<cv::Point2f>& charucoCorners, const std::vector<int>& charucoIds) {
        if (m_calibType == MANUAL) {
            if (m_takePicture.getValue() && charucoIds.size() == 36) {
                m_numberOfPictureCalibration++;
                std::cout << m_numberOfPictureCalibration << " pictures taken for calibration" << std::endl;
                m_charucoCornersCalibration.push_back(charucoCorners);
                m_charucoIdsCalibration.push_back(charucoIds);
                m_takePicture.setValue(false);
            }
        } else if (m_calibType == AUTOMATIC) {
            if (!m_initCalibration && charucoIds.size() == 36) {
                m_lastCapturedPosition = charucoCorners;
                m_lastPosition = m_lastCapturedPosition;
                m_initCalibration = true;
            } else if (charucoIds.size() == 36) {
                bool isDifferent = false;
                for (size_t i = 0; i < charucoCorners.size() && !isDifferent; i++) {
                    cv::Point2f diff(charucoCorners[i].x - m_lastCapturedPosition[i].x,
                                     charucoCorners[i].y - m_lastCapturedPosition[i].y);
                    if (diff.x >= m_thresholdCharuco.getValue() || diff.y >= m_thresholdCharuco.getValue())
                        isDifferent = true;
                }
                if (isDifferent) {
                    m_numberOfPictureCalibration++;
                    std::cout << "NumberOfPictures: " << m_numberOfPictureCalibration << std::endl;
                    m_lastCapturedPosition = charucoCorners;
                    m_charucoCornersCalibration.push_back(charucoCorners);
                    m_charucoIdsCalibration.push_back(charucoIds);
                } else {
                    m_lastPosition = charucoCorners;
                }
            }
        }
    }
};

} // namespace assist::opencv::aruco
