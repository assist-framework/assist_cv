#pragma once

#include <opencvplugin/BaseOpenCVStreamer.h>
#include <stdio.h>

#include <atomic>
#include <string>
#include <thread>
#include <mutex>

#include "opencv2/opencv.hpp"

namespace sofa {

namespace opencvplugin {

namespace streamer {

// class EvHandler : public core::objectmodel::BaseObject {
// public:

//     SOFA_CLASS(EvHandler,core::objectmodel::BaseObject);

//     EvHandler() {
//         this->f_listening.setValue(true);
//     }

//     void handleEvent(sofa::core::objectmodel::Event *event) {
//         // std::cout << "Event " << std::endl;
//     }

// };

/*!
 * \class OpenCVCameraStreamer
 * \brief a class that streams images from camera
 */
class OpenCVCameraStreamer : public BaseOpenCVStreamer {
   public:
    SOFA_CLASS(OpenCVCameraStreamer, BaseOpenCVStreamer);

    Data<int> d_cameraId;
    Data<bool> d_autofocusOff;
    DataCallback c_cameraId;

    /*!
     * \fn OpenCVCameraStreamer()
     * \brief default constructor
     */
    OpenCVCameraStreamer()
    : d_cameraId(initData(&d_cameraId, 0, "cameraID", "this")), d_autofocusOff(initData(&d_autofocusOff, true, "autofocusOff", "disable autofocus")) {
        m_cap_thread = NULL;
        m_run_thread = 0;
        c_cameraId.addInput(&d_cameraId);
        c_cameraId.addCallback(std::bind(&OpenCVCameraStreamer::createCapture, this));
    }

    /*!
     * \fn ~OpenCVCameraStreamer()
     * \brief destructor
     */
    ~OpenCVCameraStreamer() {
        stopThread();
        if (m_cap_thread != NULL) delete m_cap_thread;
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

    /*!
     * \fn void initialize()
     * \brief initialize camera streaming
     */
    void createCapture() {
        stopThread();
        if (m_cap_thread != NULL) delete m_cap_thread;

        m_cap_thread = new cv::VideoCapture(d_cameraId.getValue(), cv::CAP_V4L);

        if (!m_cap_thread->isOpened()) {
            m_cap_thread = NULL;
            std::cout << "Error cannot open the camera " << d_cameraId.getValue() << std::endl;
            return;
        }

        if (!d_autofocusOff.getValue()) {
            m_cap_thread->set(cv::CAP_PROP_AUTOFOCUS, 0);
            std::cout << "Autofocus disabled " << std::endl;
        }

        m_thread = std::thread([=] () {
            m_run_thread = 1;
            while (m_run_thread) {
                m_cap_thread->grab();
            }
        });
    }

    /*!
     * \fn void decodeImage(cv::Mat & img)
     * \brief decode streamed image
     * \param[out] img : decoded image
     */
    void decodeImage(cv::Mat &img) override {
        m_cap_thread->retrieve(img);
    }

   public:
    std::thread m_thread;
    std::atomic_int m_run_thread;
    cv::VideoCapture *m_cap_thread;
};

}  // namespace streamer

}  // namespace opencvplugin

}  // namespace sofa
