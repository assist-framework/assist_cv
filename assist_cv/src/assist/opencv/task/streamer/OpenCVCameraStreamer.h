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

    core::Params<int> d_cameraId;
    core::Params<bool> d_autofocusOff;
    core::Params<int> d_colorSpaceConvert;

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
    , d_height(initParams(&d_height, 640, "Height", "Height of the image"))
    , d_width(initParams(&d_width, 480, "Width", "Width of the image"))
    {
        auto callback = [this](core::TaskEvent_Modification *) { createCapture(); };
        d_cameraId.signal_modification.add_callback(callback);
        d_height.signal_modification.add_callback(callback);
        d_width.signal_modification.add_callback(callback);

        m_cap_thread = NULL;
        m_run_thread = 0;

        createCapture();
    }

    /*!
     * \fn ~OpenCVCameraStreamer()
     * \brief destructor
     */
    virtual ~OpenCVCameraStreamer() {
        stopThread();
        if (m_cap_thread != NULL) {
            delete m_cap_thread;
        }
        m_cap_thread = NULL;
    }

    void stopThread() {
        if (m_run_thread) {
            m_run_thread = 0;
            m_thread.join();
        }
    }

    /*!
     * \fn void initialize()
     * \brief initialize camera streaming
     */
    void createCapture() {
        stopThread();

        if (m_cap_thread != NULL) delete m_cap_thread;
        m_cap_thread = new cv::VideoCapture(d_cameraId.getValue(), cv::CAP_V4L);
        m_cap_thread->set(cv::CAP_PROP_FRAME_HEIGHT, d_height.getValue());
        m_cap_thread->set(cv::CAP_PROP_FRAME_WIDTH, d_width.getValue());
        // int res_width = m_cap_thread->get(cv::CAP_PROP_FRAME_WIDTH);
        // int res_height = m_cap_thread->get(cv::CAP_PROP_FRAME_HEIGHT);
        // std::cout << "Resolution: " << res_width << "x" << res_height << std::endl;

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

        m_thread = std::thread(std::bind(&OpenCVCameraStreamer::thread_job,this));
    }

    /*!
     * \fn void decodeImage(cv::Mat & img)
     * \brief decode streamed image
     * \param[out] img : decoded image
     */
    void decodeImage(cv::Mat & img) override {
        if (!m_cap_thread) return;

        m_run_thread = 2; //notify thread we want an image
        while (m_run_thread == 2) ; //wait that for the thread

        m_cap_thread->retrieve(img);
        m_run_thread = 1;
        if (d_colorSpaceConvert.getValue()) {
            cvtColor(img,img,d_colorSpaceConvert.getValue());
        }
    }

private:
    void thread_job() {
        m_run_thread = 1;

        while (m_run_thread) {
            if (m_run_thread == 1) m_cap_thread->grab(); // 1 is normal model
            else if (m_run_thread == 2) { // main thread wants an image we wait it finished
                m_run_thread = 3; // notify main thread we are waiting
                while (m_run_thread==3) ;// we sleep until the main thread has retreive the image
            } else std::cerr << "m_run_thread has an invalid value " << m_run_thread << std::endl;
        }
    }

    std::thread m_thread;
    std::atomic_int m_run_thread;
    cv::VideoCapture *m_cap_thread;
};

}
