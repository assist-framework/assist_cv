#pragma once

#include <opencv2/aruco/dictionary.hpp>
#include <opencv2/aruco/charuco.hpp>
#include <opencv2/calib3d.hpp>
#include <opencv2/core/types.hpp>
#include <assist/core/model/TaskNode.h>
#include <assist/image/data/ImageData.h>
#include <assist/core/components/RTScheduler.h>
#include <assist/image/data/ProjectionTypes.h>


#include "assist/opencv/task/BaseOpenCVTracker.h"
#include "assist/opencv/task/BaseOpenCVStreamer.h"

#include <fstream>


#define GRID_DISTANCE 22.8
#define THRESHOLD 22.8*6-0.001
#define THRESHOLD_CHARUCO 4

namespace assist::opencv::aruco {

typedef enum {
    ARUCO,
    CHARUCO
}Generate ;

typedef enum {
    MANUAL,
    AUTOMATIC
}Calibration;


class ArucoDetection : public TaskNode {
public:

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
        : d_inputImage(initLink(&d_inputImage, "inputImage", "inputImage"))
        , d_drawCircleCoordinates(initLink(&d_drawCircleCoordinates, "drawCircleCoordinates", "drawCircleCoordinates"))
        , d_transformationMatrix(initLink(&d_transformationMatrix, "transformationMatrix", "transformationMatrix"))
        , d_rotationBoard(initLink(&d_rotationBoard, "rotationBoard", "rotation"))
        , d_translationBoard(initLink(&d_translationBoard, "translationBoard", "translation"))
        , d_numberOfDetectedCorners(initLink(&d_numberOfDetectedCorners, "numberOfDetectedCorners", "numberOfDetectedCorners"))
        , m_drawMarkers(initParams(&m_drawMarkers,false, "drawMarkers", "drawMarkers"))
        , m_computeCalibration(initParams(&m_drawMarkers,false, "computeCalibration", "computeCalibration"))
        , m_takePicture(initParams(&m_drawMarkers,false, "takePicture", "takePicture"))
        , m_idToTrack(initParams(&m_idToTrack,23, "idToTrack", "idToTrack"))
        , m_markerCorners(0)
        , m_lastCapturedPosition(0)
        , m_lastPosition(0)
        , m_numberOfPictureCalibration(0)
        , m_initCalibration(false)
    {
        installTask("execute", std::bind(&ArucoDetection::execute,this,std::placeholders::_1))
                .addRequirements<core::TaskRequirement_Connected>({&d_inputImage})
                .addInputs<core::TaskInput_OnEvent<core::TaskEvent_Modification> >({&d_inputImage})
                .addInputs<core::TaskInput_OnTaskValidation >();

        m_dictionary = cv::aruco::getPredefinedDictionary(cv::aruco::DICT_6X6_250);
        m_charucoBoard = cv::aruco::CharucoBoard::create(7, 7, 0.02f, 0.01f, m_dictionary);
        m_cameraMatrix = cv::Mat::eye(3,3,CV_64F);
        m_distCoeffs = cv::Mat::zeros(8, 1, CV_64F);

        m_calibType = Calibration::MANUAL;

        //generateMarker(ARUCO);
        setDefaultCameraParameters();

    }

    void setDefaultCameraParameters(){

        const double fx = 876.0;
        const double s = 0.0;
        const double x0 = 320.0;
        const double fy = 873.0;
        const double y0 = 240.0;

        m_cameraMatrix.at<double>(0,0) = fx;
        m_cameraMatrix.at<double>(0,1) = s;
        m_cameraMatrix.at<double>(0,2) = x0;
        m_cameraMatrix.at<double>(1,0) = 0.0;
        m_cameraMatrix.at<double>(1,1) = fy;
        m_cameraMatrix.at<double>(1,2) = y0;
        m_cameraMatrix.at<double>(2,0) = 0.0;
        m_cameraMatrix.at<double>(2,1) = 0.0;
        m_cameraMatrix.at<double>(2,2) = 1.0;

        m_distCoeffs.at<double>(0,0) = -0.111744;
        m_distCoeffs.at<double>(0,1) = 1.505416;
        m_distCoeffs.at<double>(0,2) = -0.003552;
        m_distCoeffs.at<double>(0,3) = 0.005262;
        m_distCoeffs.at<double>(0,4) = -6.800295;
    }


    void generateMarker(Generate g){
        switch(g)
        {
         //// Generate one single Aruco marker
        case ARUCO:
        {
            cv::Mat markerImage;
            cv::Ptr<cv::aruco::Dictionary> dictionary = cv::aruco::getPredefinedDictionary(cv::aruco::DICT_6X6_250);
            int number = 100;
            cv::aruco::drawMarker(dictionary, number, 200, markerImage, 1);
            cv::imwrite("Marker100.png", markerImage);
            break;
        }
        //// Generate a board for camera calibration (CharucoBoard)
        case CHARUCO:
        {
            cv::Mat boardImage;
            cv::Ptr<cv::aruco::CharucoBoard> charucoBoard = cv::aruco::CharucoBoard::create(7, 7, 0.02f, 0.01f, m_dictionary);
            charucoBoard->draw(cv::Size(900, 900), boardImage, 100);
            cv::imwrite("CharucoBoard.png", boardImage);
            break;
        }
        }
    }


    void execute(core::TaskEvent *) {
        detectMarkers();
}


    void detectMarkers() {

        if (d_inputImage.isConnected() && !d_inputImage.getValue().empty()) {

            //Detect markers on the image
            std::vector<int> markerIds;
            const cv::Mat& image = d_inputImage.getValue().asCVMat();
            cv::aruco::detectMarkers(image, m_dictionary, m_markerCorners, markerIds);

            //Draw markers on image
            if (m_drawMarkers.getValue() && markerIds.size() > 0)
                cv::aruco::drawDetectedMarkers(image, m_markerCorners, markerIds);

            //Compute the pose of one marker using PnP
            cv::Mat objPoints(4, 1, CV_32FC3);
            float markerLength = 0.0041;
            objPoints.ptr<cv::Vec3f>(0)[0] = cv::Vec3f(-markerLength/2.f, markerLength/2.f, 0);
            objPoints.ptr<cv::Vec3f>(0)[1] = cv::Vec3f(markerLength/2.f, markerLength/2.f, 0);
            objPoints.ptr<cv::Vec3f>(0)[2] = cv::Vec3f(markerLength/2.f, -markerLength/2.f, 0);
            objPoints.ptr<cv::Vec3f>(0)[3] = cv::Vec3f(-markerLength/2.f, -markerLength/2.f, 0);
            for (unsigned i=0; i<markerIds.size(); i++) {
                if (markerIds[i] == m_idToTrack.getValue()) {
                    //cv::Vec3d rvecs, tvecs;
                    std::vector<double> rvecs,tvecs;
                    cv::solvePnP(objPoints,m_markerCorners[i],m_cameraMatrix, m_distCoeffs,rvecs, tvecs);
                    cv::drawFrameAxes(image, m_cameraMatrix, m_distCoeffs, rvecs, tvecs, 0.005);
                }
            }

            //Compute charuco corners and draw them on the image
            if (markerIds.size()>0) {
                std::vector<cv::Point2f> charucoCorners;
                std::vector<int> charucoIds;
                cv::aruco::interpolateCornersCharuco(m_markerCorners, markerIds, image, m_charucoBoard, charucoCorners, charucoIds);
                cv::Scalar color = cv::Scalar(0, 0, 255);
                cv::aruco::drawDetectedCornersCharuco(image, charucoCorners, charucoIds, color);

                if (d_numberOfDetectedCorners.isConnected())
                    d_numberOfDetectedCorners.setValue(charucoIds.size());

                //Compute the pose of the charuco board and draw the axis
                std::vector<double> rvec, tvec;
                bool valid = cv::aruco::estimatePoseCharucoBoard(charucoCorners,charucoIds,m_charucoBoard,m_cameraMatrix,m_distCoeffs,rvec,tvec);
                if (valid){
                     cv::drawFrameAxes(image, m_cameraMatrix, m_distCoeffs, rvec, tvec, 0.1f);
                     if (d_rotationBoard.isConnected() && d_translationBoard.isConnected()){
                         d_rotationBoard.setValue(rvec);
                         d_translationBoard.setValue(tvec);
                     }
                }


            //Camera calibration (intrisic parameters)
            if (m_computeCalibration.getValue()) {

                switch (m_calibType) {
                case MANUAL:
                {
                    if(m_takePicture.getValue() && (charucoIds.size()==36)){
                        m_numberOfPictureCalibration += 1;
                        std::cout << m_numberOfPictureCalibration << " pictures taken for calibration" << std::endl;
                        m_charucoCornersCalibration.push_back(charucoCorners);
                        m_charucoIdsCalibration.push_back(charucoIds);
                        m_takePicture.setValue(false);
                    }
                    break;
                }
                case AUTOMATIC:
                {
                    if (!m_initCalibration && charucoIds.size()==36){
                        m_lastCapturedPosition = charucoCorners;
                        m_lastPosition = m_lastCapturedPosition;
                        m_initCalibration = true;
                    }

                    else {

                        if (charucoIds.size()==36) {
                            bool isDifferentToLastCapturedPosition = false;
                            unsigned i=0;

                            while( i<charucoCorners.size() && !isDifferentToLastCapturedPosition){
                                cv::Point2f diff(charucoCorners[i].x - m_lastCapturedPosition[i].x,
                                                 charucoCorners[i].y - m_lastCapturedPosition[i].y);
                                if (diff.x >= THRESHOLD_CHARUCO || diff.y >= THRESHOLD_CHARUCO ) {
                                    isDifferentToLastCapturedPosition = true;
                                }
                                else
                                     i++;
                            }

                            if(isDifferentToLastCapturedPosition) {
                                        m_numberOfPictureCalibration+=1;
                                        std::cout << "NumberOfPictures: " << m_numberOfPictureCalibration << std::endl;
                                        m_lastCapturedPosition = charucoCorners;
                                        m_charucoCornersCalibration.push_back(charucoCorners);
                                        m_charucoIdsCalibration.push_back(charucoIds);
                             }
                              else {
                                   m_lastPosition = charucoCorners;
                            }


                        }

                        }
                }
            }
            }
            }


            if(!m_computeCalibration.getValue() && m_charucoCornersCalibration.size() !=0) {
                std::cout << "Compute calibration..." << std::endl;
                const int width = d_inputImage.getValue().width();
                const int height = d_inputImage.getValue().height();
                cv::Mat cameraMatrix = cv::Mat::eye(3, 3, CV_64F);
                cv::Mat distCoeffs = cv::Mat::zeros(8, 1, CV_64F);
                std::vector<cv::Mat> rvecs, tvecs;

                int numberOfFrames = m_charucoCornersCalibration.size();
                std::vector<std::vector<cv::Point3f>> objectPoints;
                objectPoints.resize(numberOfFrames);

                //Construct corresponding points in real world coordinate system
                std::vector<cv::Point3f> correspondingPoints;
                correspondingPoints.resize(36);

                double x=0.0, y=0.0;

                for (int i=0; i<36; i++) {
                    correspondingPoints[i] = cv::Point3f(x,y,0);
                    y+=GRID_DISTANCE;
                    if (y>=THRESHOLD){
                        y=0;
                        x+=GRID_DISTANCE;
                    }
                }


                for (int frame=0; frame<numberOfFrames; frame++) {
                    int numberOfCornerDetected = m_charucoCornersCalibration[frame].size();
                    for (int i=0; i<numberOfCornerDetected; i++) {
                        int id = m_charucoIdsCalibration[frame][i];
                        objectPoints[frame].push_back(correspondingPoints[id]);
                    }
                }

                double err = cv::calibrateCamera(objectPoints, m_charucoCornersCalibration, cv::Size(width,height), cameraMatrix, distCoeffs, rvecs, tvecs);
                std::cout << "retroprojection error: " << err << std::endl;

                m_cameraMatrix = cameraMatrix;
                m_distCoeffs = distCoeffs;
                m_charucoCornersCalibration.clear();
                m_charucoIdsCalibration.clear();
                m_numberOfPictureCalibration = 0;

                for (int i=0; i<9;i++)
                    std::cout << m_cameraMatrix.at<double>(0,i) << std::endl;

                std::cout << "End of calibration" << std::endl;

            }

        }

    }


    cv::Mat StdToMat(const Vector3& v){
        cv::Mat mat(4,1,CV_64F);
        for (int j=0;j<3;j++){
                mat.at<double>(j,0) = v[j];
            }
        mat.at<double>(3,1) = 1.0;
        return mat;
    }

    cv::Mat StdToMatRotation(const std::vector<std::vector<double>>& v){
        cv::Mat mat(3,3,CV_64F);
        for (int i=0; i<3; i++){
            for (int j=0;j<3;j++){
                mat.at<double>(i,j) = v[i][j];
            }
        }
        return mat;
    }

    cv::Mat StdToMatTranslation(const std::vector<std::vector<double>>& v){
        cv::Mat mat(3,1,CV_64F);
        mat.at<double>(0,0) = v[0][3];
        mat.at<double>(0,1) = v[1][3];
        mat.at<double>(0,2) = v[2][3];
        return mat;
    }



};

}

