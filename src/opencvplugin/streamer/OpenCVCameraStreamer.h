#pragma once

#include <opencvplugin/BaseOpenCVStreamer.h>
#include <stdio.h>

#include <atomic>
#include <string>
#include <thread>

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
    OpenCVCameraStreamer() : d_cameraId(initData(&d_cameraId, 0, "cameraID", "this")), d_autofocusOff(initData(&d_autofocusOff, true, "autofocusOff", "disable autofocus")) {
        m_cap_thread = NULL;
//        run_thread   = 0;
        c_cameraId.addInput(&d_cameraId);
        c_cameraId.addCallback(std::bind(&OpenCVCameraStreamer::init, this));
    }

    /*!
     * \fn ~OpenCVCameraStreamer()
     * \brief destructor
     */
    ~OpenCVCameraStreamer() {
//        if (run_thread) {
//            run_thread = 0;
//            thread.join();
//        }

        if (m_cap_thread != NULL) delete m_cap_thread;
        m_cap_thread = NULL;
    }

    virtual void grabImage() {
        if (m_cap_thread) m_cap_thread->grab();
    }

//    static void parallel_thread(OpenCVCameraStreamer *simu) {
//        while (simu->run_thread) {
//            ////        simu->m_cap_thread->grab();
//            ////        simu->m_cap_thread->retrieve(simu->m_image_thread);
//            simu->m_cap_thread->read(simu->m_image_thread);
//            std::this_thread::sleep_for(std::chrono::duration<long, std::micro>(100));
//        }
//    }

    /*!
     * \fn void initialize()
     * \brief initialize camera streaming
     */
    void init() override {
//        if (run_thread) {  // stop the thread
//            run_thread = 0;
//            thread.join();
//        }

        if (m_cap_thread != NULL) delete m_cap_thread;

        m_cap_thread = new cv::VideoCapture(d_cameraId.getValue(), cv::CAP_V4L);

        if (!m_cap_thread->isOpened()) {
            m_cap_thread = NULL;
            std::cout << "Error cannot open the camera " << d_cameraId.getValue() << std::endl;
            return;
        }

        //        m_cap_thread->set(cv::CAP_PROP_FRAME_WIDTH,1280);
        //        m_cap_thread->set(cv::CAP_PROP_FRAME_HEIGHT,800);

        if (!d_autofocusOff.getValue()) {
            m_cap_thread->set(cv::CAP_PROP_AUTOFOCUS, 0);
            std::cout << "Autofocus disabled " << std::endl;
        }

        m_cap_thread->grab();
//        m_cap_thread->retrieve(m_image_thread);

//        if (!run_thread) {
//            run_thread = 1;
//            thread     = std::thread(parallel_thread, this);
//        }

        // m_evHandler = sofa::core::objectmodel::New<EvHandler>();
    }

    /*!
     * \fn void decodeImage(cv::Mat & img)
     * \brief decode streamed image
     * \param[out] img : decoded image
     */
    void decodeImage(cv::Mat &img) override {
        m_cap_thread->retrieve(img);
//        std::cout << "DECODE IMAGE" << std::endl;
//        if (!run_thread) init();
//        m_image_thread.copyTo(img);
    }

   public:
//    std::thread thread;
//    std::atomic_int run_thread;
    cv::VideoCapture *m_cap_thread;

//    cv::Mat m_image_thread;

    // EvHandler::SPtr m_evHandler;
};

}  // namespace streamer

}  // namespace opencvplugin

}  // namespace sofa
