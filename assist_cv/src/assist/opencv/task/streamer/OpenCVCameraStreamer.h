#pragma once

#include "assist/opencv/task/BaseOpenCVStreamer.h"
#include <stdio.h>

#include <atomic>
#include <string>
#include <thread>
#include <mutex>

#include "opencv2/opencv.hpp"
namespace assist::opencv::streamer {

// class EvHandler : public core::BaseObject {
// public:

//     EvHandler() {
//         this->f_listening.setValue(true);
//     }

//     void handleEvent(core::Event *event) {
//         // std::cout << "Event " << std::endl;
//     }

// };

/*!
 * \class OpenCVCameraStreamer
 * \brief a class that streams images from camera
 */
class OpenCVCameraStreamer : public BaseOpenCVStreamer {
public:

    std::thread m_thread;
    std::atomic_int m_run_thread;
    cv::VideoCapture *m_cap_thread;

    core::Params<int> d_cameraId;
    core::Params<bool> d_autofocusOff;
    core::Params<int> d_colorSpaceConvert;

    cv::Mat* m_bufferWrite;
    cv::Mat* m_bufferRead;

    std::mutex m_mutex;

    core::Params<int> d_height;
    core::Params<int> d_width;

    /*!
     * \fn OpenCVCameraStreamer()
     * \brief default constructor
     */
    OpenCVCameraStreamer()

    : d_cameraId(initParams(&d_cameraId, 0, "cameraID", "this"))
    , d_autofocusOff(initParams(&d_autofocusOff, true, "autofocusOff", "disable autofocus"))
    , d_colorSpaceConvert(initParams(&d_colorSpaceConvert, 4, "colorSpaceConvert", "color Space Convert"))
    , m_bufferWrite(NULL)
    , m_bufferRead(NULL)
    , d_height(initParams(&d_height, 640, "Height", "Height of the image"))
    , d_width(initParams(&d_width, 480, "Width", "Width of the image"))
    {
        d_cameraId.addCallback(std::bind(&OpenCVCameraStreamer::createCapture,this));
        d_height.addCallback(std::bind(&OpenCVCameraStreamer::createCapture,this));
        d_width.addCallback(std::bind(&OpenCVCameraStreamer::createCapture,this));
        m_cap_thread = NULL;
        m_run_thread = 0;
    }

    /*!
     * \fn ~OpenCVCameraStreamer()
     * \brief destructor
     */
    ~OpenCVCameraStreamer() {
        stopThread();
        if (m_cap_thread != NULL) {
            delete m_cap_thread;
        }
        //        m_cap_thread->set(cv::CAP_PROP_FRAME_HEIGHT, d_height.getValue());
        //        m_cap_thread->set(cv::CAP_PROP_FRAME_WIDTH, d_width.getValue());
        m_cap_thread = NULL;
    }

    void stopThread() {
        if (m_run_thread) {
            m_run_thread = 0;
            m_thread.join();
        }
    }

    void init() {
        createCapture();
    }

    void switchBuffer(){
        const std::lock_guard<std::mutex> lock(m_mutex);
        cv::Mat* temp = m_bufferWrite;
        m_bufferWrite = m_bufferRead;
        m_bufferRead = temp;
    }

    /*!
     * \fn void initialize()
     * \brief initialize camera streaming
     */
    void createCapture() {
        stopThread();
//        int height = 640;
//        int width = 480;
//        if (d_resolution.isConnected()){
//            Vec2u resolution = d_resolution.getValue();
//            if((resolution[0]!=0) or (resolution[1]!=0)){
//                width = resolution[0];
//                height = resolution[1];
//            }
//        }
        if (m_cap_thread != NULL) delete m_cap_thread;
        m_cap_thread = new cv::VideoCapture(d_cameraId.getValue(), cv::CAP_V4L);
        m_cap_thread->set(cv::CAP_PROP_FRAME_HEIGHT, d_height.getValue());
        m_cap_thread->set(cv::CAP_PROP_FRAME_WIDTH, d_width.getValue());
        int res_width = m_cap_thread->get(cv::CAP_PROP_FRAME_WIDTH);
        int res_height = m_cap_thread->get(cv::CAP_PROP_FRAME_HEIGHT);
        std::cout << "Resolution: " << res_width << "x" << res_height << std::endl;



        if (!m_cap_thread->isOpened()) {
            m_cap_thread = NULL;
            std::cout << "Error cannot open the camera " << d_cameraId.getValue() << std::endl;
            return;
        }
        m_cap_thread->set(cv::CAP_PROP_FRAME_HEIGHT, d_height.getValue());
        m_cap_thread->set(cv::CAP_PROP_FRAME_WIDTH, d_width.getValue());
        if (!d_autofocusOff.getValue()) {
            m_cap_thread->set(cv::CAP_PROP_AUTOFOCUS, 0);
            std::cout << "Autofocus disabled " << std::endl;
        }

        m_thread = std::thread([this] () {
            m_run_thread = 1;
            {
                const std::lock_guard<std::mutex> lock(m_mutex);
                m_bufferRead = new cv::Mat;
                m_bufferWrite = new cv::Mat;
            }

            while (m_run_thread) {
                m_cap_thread->grab();
                if (d_image.isConnected()) {
                    switchBuffer();
                    if(m_cap_thread){
                        m_cap_thread->retrieve(*m_bufferWrite);
                    }
                }
            }

       });
}


    /*!
     * \fn void decodeImage(cv::Mat & img)
     * \brief decode streamed image
     * \param[out] img : decoded image
     */
    void decodeImage(cv::Mat & img) override {
        const std::lock_guard<std::mutex> lock(m_mutex);
        if((m_bufferRead != NULL) && (!m_bufferRead->empty())){
            cv::Mat img2;
            m_bufferRead->copyTo(img2);
//            cv::Mat dst = source.clone();
//            img = img2.cl\one();
            if (d_colorSpaceConvert.getValue() != 0)
                cvtColor(img2,img,d_colorSpaceConvert.getValue());
         }

    }



};

}
