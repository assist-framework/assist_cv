#pragma once

#include <opencv2/aruco/dictionary.hpp>
#include <opencv2/aruco/charuco.hpp>
#include <opencv2/calib3d.hpp>
#include <assist/core/model/TaskNode.h>
#include <assist/image/data/ImageData.h>
#include <assist/core/components/RTScheduler.h>

#include "assist/opencv/task/BaseOpenCVTracker.h"
#include "assist/opencv/task/BaseOpenCVStreamer.h"

#include <fstream>


#define GRID_DISTANCE 22.8
#define THRESHOLD 22.8*6-0.001

namespace assist::opencv::aruco {

typedef enum {
    ARUCO,
    CHARUCO
}Generate ;

class ArucoDetection : public BaseOpenCVTracker {
public:

    core::DataLinkIn<OpenCVImageData> d_inputImage;
    //core::DataLinkOut<std::vector<double>> d_rotation;
    //core::DataLinkOut<std::vector<double>> d_translation;
    core::Params<bool> m_drawMarkers;
    core::Params<bool> m_computeCalibration;
    core::Params<bool> m_takePicture;
    core::Params<int> m_idToTrack;

    cv::Mat m_cameraMatrix;
    cv::Mat m_distCoeffs;

    cv::Ptr<cv::aruco::Dictionary> m_dictionary;
    cv::Ptr<cv::aruco::CharucoBoard> m_charucoBoard;
    std::vector<int> m_markerIds;
    std::vector<std::vector<cv::Point2f>> m_markerCorners;

    std::vector<std::vector<cv::Point2f>> m_charucoCornersCalibration;
    std::vector<std::vector<int>> m_charucoIdsCalibration;
    int m_numberOfPictureCalibration;



    ArucoDetection()
        : d_inputImage(initLink(&d_inputImage, "inputImage", "inputImage"))
        //, d_rotation(initLink(&d_rotation, "rotation", "rotation"))
        //, d_translation(initLink(&d_translation, "translation", "translation"))
        , m_drawMarkers(initParams(&m_drawMarkers,false, "drawMarkers", "drawMarkers"))
        , m_computeCalibration(initParams(&m_drawMarkers,false, "computeCalibration", "computeCalibration"))
        , m_takePicture(initParams(&m_drawMarkers,false, "takePicture", "takePicture"))
        , m_idToTrack(initParams(&m_idToTrack,23, "idToTrack", "idToTrack"))
        , m_numberOfPictureCalibration(0)
        , m_markerCorners(0)
    {
        installTask({&d_inputImage}, std::bind(&BaseOpenCVTracker::execute,this))
                .addPolicy<core::TaskPolicy_Required>(std::list<core::BaseLink*>{&d_inputImage});

        m_dictionary = cv::aruco::getPredefinedDictionary(cv::aruco::DICT_6X6_250);
        m_charucoBoard = cv::aruco::CharucoBoard::create(7, 7, 0.02f, 0.01f, m_dictionary);
        m_cameraMatrix = cv::Mat::eye(3, 3, CV_64F);
        m_distCoeffs = cv::Mat::zeros(8, 1, CV_64F);

        //generateMarker(ARUCO);
        setDefaultCameraParameters();

    }

    void setDefaultCameraParameters(){
        m_cameraMatrix.at<double>(0,0) = 834.787735;
        m_cameraMatrix.at<double>(0,1) = 0.0;
        m_cameraMatrix.at<double>(0,2) = 339.721417;
        m_cameraMatrix.at<double>(0,3) = 0.0;
        m_cameraMatrix.at<double>(0,4) = 829.690006;
        m_cameraMatrix.at<double>(0,5) = 204.831370;
        m_cameraMatrix.at<double>(0,6) = 0.0;
        m_cameraMatrix.at<double>(0,7) = 0.0;
        m_cameraMatrix.at<double>(0,8) = 1.0;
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


    void execute() override{
        detectMarkers();
    }



//    void detectCharuco(const cv::Mat& image, cv::Ptr<cv::aruco::CharucoBoard> charucoBoard,
//                       std::vector<cv::Point2f> &markerCorners, std::vector<int> &markerIds) {

//        //std::vector<std::vector<cv::Point2f>> rejectedCorners;
//        const cv::Ptr<cv::aruco::DetectorParameters> params = cv::aruco::DetectorParameters::create();
//        params->cornerRefinementMethod = cv::aruco::CORNER_REFINE_CONTOUR;
//        params->cornerRefinementWinSize = 31;

//        std::vector<cv::Point2f> markerCornersTest;
//        std::vector<int> markerIdsTest;

//        cv::aruco::detectMarkers(d_inputImage.getValue().asCVMat(), m_dictionary, markerCornersTest, markerIdsTest);//, params, rejectedCorners);

//        //cv::aruco::detectMarkers(d_inputImage.getValue().asCVMat(), m_dictionary, markerCorners, markerIds);//, params, rejectedCorners);

//        std::vector<cv::Point2f> charucoCorners;
//        std::vector<int> charucoIds;
//        cv::aruco::interpolateCornersCharuco(markerCorners, markerIds, image, charucoBoard, charucoCorners, charucoIds);
//        cv::aruco::drawDetectedCornersCharuco(image, charucoCorners, charucoIds);
//    }


//    std::vector<cv::Point3f> detectedCharucoPoints(std::vector<cv::Point3f> charucoPoints, std::vector<int> charucoIds)
//    {
//        std::vector<cv::Point3f> detectedObjectPoints(charucoIds.size());
//        for (size_t i = 0; i < charucoIds.size(); i++)	{
//            detectedObjectPoints[i] = charucoPoints[charucoIds[i]];
//        }
//        return detectedObjectPoints;
//    }



    void cameraCalibration() {
//        cv::Ptr<cv::aruco::CharucoBoard> charucoBoard = cv::aruco::CharucoBoard::create(7, 7, 0.02f, 0.01f, m_dictionary);
//        std::vector<std::vector<cv::Point2f>> imagePoints;
//        std::vector<std::vector<cv::Point3f>> objectPoints;
//        //std::vector<cv::Point3f> charucoPoints = BuildObjectPoints(6, 6, 22.8f);

//        std::vector<cv::Point2f> corners;
//        std::vector<int> charucoIds;
//        detectCharuco(d_inputImage.getValue().asCVMat(),charucoBoard, corners, charucoIds);
////        if (corners.size() > 6) {
////            imagePoints.push_back(corners);
////            objectPoints.push_back(detectedCharucoPoints(charucoPoints, charucoIds));
////        }


    }



    void detectMarkers() {
        if (d_inputImage.isConnected() && !d_inputImage.getValue().empty()) {

            std::vector<int> markerIds;
            const cv::Mat& image = d_inputImage.getValue().asCVMat();
            cv::aruco::detectMarkers(image, m_dictionary, m_markerCorners, markerIds);

            //Draw markers on image
            if (m_drawMarkers.getValue()) {
            if (markerIds.size() > 0)
                cv::aruco::drawDetectedMarkers(image, m_markerCorners, markerIds);
            }

            cv::Mat objPoints(4, 1, CV_32FC3);
            float markerLength = 0.0041;
            objPoints.ptr<cv::Vec3f>(0)[0] = cv::Vec3f(-markerLength/2.f, markerLength/2.f, 0);
            objPoints.ptr<cv::Vec3f>(0)[1] = cv::Vec3f(markerLength/2.f, markerLength/2.f, 0);
            objPoints.ptr<cv::Vec3f>(0)[2] = cv::Vec3f(markerLength/2.f, -markerLength/2.f, 0);
            objPoints.ptr<cv::Vec3f>(0)[3] = cv::Vec3f(-markerLength/2.f, -markerLength/2.f, 0);

            for (int i=0; i<markerIds.size(); i++) {
                if (markerIds[i] == m_idToTrack.getValue()) {
                    //cv::Vec3d rvecs, tvecs;
                    std::vector<double> rvecs,tvecs;
                    cv::solvePnP(objPoints,m_markerCorners[i],m_cameraMatrix, m_distCoeffs,rvecs, tvecs);
                    cv::drawFrameAxes(image, m_cameraMatrix, m_distCoeffs, rvecs, tvecs, 0.005);
                    //d_rotation->setValue(rvecs);
                    //d_translation->setValue(tvecs);
                }
            }


            if (m_computeCalibration.getValue()){
                if (markerIds.size()!=0) {

                    //Compute charuco Corner and Ids and draw them on the image
                    std::vector<cv::Point2f> charucoCorners;
                    std::vector<int> charucoIds;
                    cv::aruco::interpolateCornersCharuco(m_markerCorners, markerIds, image, m_charucoBoard, charucoCorners, charucoIds);
                    cv::Scalar color = cv::Scalar(0, 0, 255);
                    cv::aruco::drawDetectedCornersCharuco(image, charucoCorners, charucoIds, color);

                    cv::Vec3d rvec, tvec;
                    bool valid = cv::aruco::estimatePoseCharucoBoard(charucoCorners,charucoIds,m_charucoBoard,m_cameraMatrix,m_distCoeffs,rvec,tvec);
                    if (valid)
                         cv::drawFrameAxes(image, m_cameraMatrix, m_distCoeffs, rvec, tvec, 0.1f);

                    if(m_takePicture.getValue() && (charucoIds.size()>4)){
                        m_numberOfPictureCalibration += 1;
                        std::cout << m_numberOfPictureCalibration << " pictures taken for calibration" << std::endl;
                        m_charucoCornersCalibration.push_back(charucoCorners);
                        m_charucoIdsCalibration.push_back(charucoIds);
                        m_takePicture.setValue(false);
                    }
               }
            }
            if(!m_computeCalibration.getValue() && m_charucoCornersCalibration.size() !=0) {
                std::cout << "Compute calibration..." << std::endl;
                const int width = d_inputImage.getValue().width();
                const int height = d_inputImage.getValue().height();
                cv::Mat cameraMatrix = cv::Mat::eye(3, 3, CV_64F);
                cv::Mat distCoeffs = cv::Mat::zeros(8, 1, CV_64F);
                cv::Mat rvecs, tvecs;

                int numberOfFrames = m_charucoCornersCalibration.size();
                std::vector<std::vector<cv::Point3f>> objectPoints;
                objectPoints.resize(numberOfFrames);

                //Construct corresponding points in real world coordinate system
                std::vector<cv::Point3f> correspondingPoints;
                correspondingPoints.resize(36);
                double x=0, y=0;
                for (int i=0; i<36; i++) {
                    correspondingPoints[i] = cv::Point3f(x,y,0);
                    y+=GRID_DISTANCE;
                    if (y>=THRESHOLD){
                        y=0;
                        x+=GRID_DISTANCE;
                    }
                }

//                for (int k=0; k<36; k++)
//                    std::cout << correspondingPoints[k] << std::endl;

                for (int frame=0; frame<numberOfFrames; frame++) {
                    int numberOfCornerDetected = m_charucoCornersCalibration[frame].size();
                    for (int i=0; i<numberOfCornerDetected; i++) {
                        int id = m_charucoIdsCalibration[frame][i];
                        objectPoints[frame].push_back(correspondingPoints[id]);
                    }
                }

                cv::calibrateCamera(objectPoints, m_charucoCornersCalibration, cv::Size(width,height), cameraMatrix, distCoeffs, rvecs, tvecs);
                m_cameraMatrix = cameraMatrix;
                m_distCoeffs = distCoeffs;
                m_charucoCornersCalibration.clear();
                m_charucoIdsCalibration.clear();
                m_numberOfPictureCalibration = 0;
                std::cout << "End of calibration" << std::endl;
            }
        }

    }

};

}
