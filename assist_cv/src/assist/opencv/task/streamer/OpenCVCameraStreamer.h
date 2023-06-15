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
    cv::Mat* m_bufferWrite;
    cv::Mat* m_bufferRead;

    core::Params<int> d_cameraId;
    core::Params<bool> d_autofocusOff;

    std::mutex m_mutex;

    /*!
     * \fn OpenCVCameraStreamer()
     * \brief default constructor
     */
    OpenCVCameraStreamer()
<<<<<<< HEAD
    : d_cameraId(initParams(&d_cameraId, 0, "cameraID", "this"))
=======
    : d_cameraId(initParams(&d_cameraId, 2, "cameraID", "this"))
>>>>>>> a4aa3316d6925fa7a553131a4afe506606c2c574
    , d_autofocusOff(initParams(&d_autofocusOff, true, "autofocusOff", "disable autofocus"))
    , m_bufferWrite(NULL)
    , m_bufferRead(NULL)
    {
        m_cap_thread = NULL;
        m_run_thread = 0;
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

<<<<<<< HEAD
=======
//                    unsigned int width = matrix_buffer.rows;
//                    unsigned int height = matrix_buffer.cols;
//                    unsigned int channel = matrix_buffer.channels();

//                    unsigned nbuchar = width*height*channel;

//                    m_frame_buffer[0] = width & 255;
//                    m_frame_buffer[1] = (width>>8) & 255;
//                    m_frame_buffer[2] = (width>>16) & 255;
//                    m_frame_buffer[3] = (width>>24) & 255;

//                    m_frame_buffer[4] = height & 255;
//                    m_frame_buffer[5] = (height>>8) & 255;
//                    m_frame_buffer[6] = (height>>16) & 255;
//                    m_frame_buffer[7] = (height>>24) & 255;

//                    m_frame_buffer[8] = channel & 255;
//                    m_frame_buffer[9] = (channel>>8) & 255;
//                    m_frame_buffer[10] = (channel>>16) & 255;
//                    m_frame_buffer[11] = (channel>>24) & 255;


//                    width = ((unsigned int)m_frame_buffer[0]) +
//                            (((unsigned int)m_frame_buffer[1])<<8) +
//                            (((unsigned int)m_frame_buffer[2])<<16) +
//                            (((unsigned int)m_frame_buffer[3])<<24);

//                    height = ((unsigned int)m_frame_buffer[4]) +
//                            (((unsigned int)m_frame_buffer[5])<<8) +
//                            (((unsigned int)m_frame_buffer[6])<<16) +
//                            (((unsigned int)m_frame_buffer[7])<<24);

//                    channel = ((unsigned int)m_frame_buffer[8]) +
//                            (((unsigned int)m_frame_buffer[9])<<8) +
//                            (((unsigned int)m_frame_buffer[10])<<16) +
//                            (((unsigned int)m_frame_buffer[11])<<24);

//                        std::mutex m;
//                        const std::lock_guard<std::mutex> lock_(m);
                       // memcpy(m_frame_buffer.data() + 3*4, (const unsigned char*)matrix_buffer.ptr() , nbuchar*sizeof(unsigned char));

                    //memcpy(m_frame_buffer.data() + 3*4, (const unsigned char*)matrix_buffer.ptr() , nbuchar*sizeof(unsigned char));

//                    d_buffer->setValue(m_frame_buffer);

//                    m_frame_buffer.clear();
//                }
//            }
//        });
//    }
>>>>>>> a4aa3316d6925fa7a553131a4afe506606c2c574

    /*!
     * \fn void decodeImage(cv::Mat & img)
     * \brief decode streamed image
     * \param[out] img : decoded image
     */
    void decodeImage(cv::Mat & img) override {
        const std::lock_guard<std::mutex> lock(m_mutex);
        if((m_bufferRead != NULL) && (!m_bufferRead->empty()))
            m_bufferRead->copyTo(img);
    }

};

}
