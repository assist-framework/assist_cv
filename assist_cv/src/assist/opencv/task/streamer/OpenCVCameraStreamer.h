#pragma once

#include "assist/opencv/task/BaseOpenCVStreamer.h"
#include <stdio.h>

#include <atomic>
#include <string>
#include <thread>
#include <mutex>
#include <chrono>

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
    static const char* getDescription() {
        return "Stream frames from an attached camera when triggered by a scheduler, with optional color conversion.";
    }


    core::Params<int> d_cameraId;
    core::Params<std::string> d_url;
    core::Params<bool> d_autofocusOff;
    core::Params<int> d_colorSpaceConvert;
    core::Params<bool> d_acquireOnInit;

    core::Params<int> d_height;
    core::Params<int> d_width;

    /*!
     * \fn OpenCVCameraStreamer()
     * \brief default constructor
     */
    OpenCVCameraStreamer()
    : d_cameraId(_init(0, "cameraID", "Camera device index (0 for the default device)"))
    , d_url(_init(std::string{}, "url", "Network camera or video-stream URL, when cameraID is not a device index"))
    , d_autofocusOff(_init(true, "autofocusOff", "Autofocus control request; actual behavior depends on the camera backend"))
    , d_colorSpaceConvert(_init(4, "colorSpaceConvert", "OpenCV color conversion code (4 is BGR to RGB)"))
    , d_acquireOnInit(_init(false, "acquireOnInit", "Acquire an initial camera frame during explicit component initialization"))
    , d_height(_init(640, "Height", "Requested capture height in pixels"))
    , d_width(_init(480, "Width", "Requested capture width in pixels"))
    {
        auto callback = [this]() { m_capture_dirty = true; };
        d_cameraId.add_callback(callback);
        d_url.add_callback(callback);
        d_height.add_callback(callback);
        d_width.add_callback(callback);

        m_cap_thread = nullptr;
        m_run_thread = false;
        m_capture_dirty = true;
    }

    /*!
     * \fn ~OpenCVCameraStreamer()
     * \brief destructor
     */
    ~OpenCVCameraStreamer() override {
        stopThread();
        if (m_cap_thread != NULL) {
            delete m_cap_thread;
        }
        m_cap_thread = NULL;
    }

    void stopThread() {
        m_run_thread = false;
        if (m_thread.joinable()) {
            m_thread.join();
        }
    }

    /*!
     * \fn void initialize()
     * \brief initialize camera streaming
     */
    // The scene can be instantiated without a physical camera. The first
    // scheduler-driven image request opens the capture instead.
    void init() override {
        if (d_acquireOnInit.getValue()) on_any_signal();
    }

    // Only actual scheduler signals may request a camera frame. In particular,
    // the load-time task validation must not open a hardware capture device.
    void on_validation(core::TaskEvent_TaskValidation *) override {}

    void createCapture() {
        stopThread();

        if (m_cap_thread != NULL) delete m_cap_thread;
        m_cap_thread = nullptr;
        try {
            m_cap_thread = d_url.getValue().empty()
                ? new cv::VideoCapture(d_cameraId.getValue(), cv::CAP_V4L)
                : new cv::VideoCapture(d_url.getValue());
        } catch (const cv::Exception & error) {
            std::cerr << "Cannot open camera capture: " << error.what() << std::endl;
            return;
        }
        m_cap_thread->set(cv::CAP_PROP_FRAME_HEIGHT, d_height.getValue());
        m_cap_thread->set(cv::CAP_PROP_FRAME_WIDTH, d_width.getValue());
        // int res_width = m_cap_thread->get(cv::CAP_PROP_FRAME_WIDTH);
        // int res_height = m_cap_thread->get(cv::CAP_PROP_FRAME_HEIGHT);
        // std::cout << "Resolution: " << res_width << "x" << res_height << std::endl;

        if (!m_cap_thread->isOpened()) {
            delete m_cap_thread;
            m_cap_thread = NULL;
            std::cerr << "Error cannot open the camera "
                      << (d_url.getValue().empty() ? std::to_string(d_cameraId.getValue()) : d_url.getValue())
                      << std::endl;
            return;
        }
        m_cap_thread->set(cv::CAP_PROP_FRAME_HEIGHT, d_height.getValue());
        m_cap_thread->set(cv::CAP_PROP_FRAME_WIDTH, d_width.getValue());
        if (!d_autofocusOff.getValue()) {
            m_cap_thread->set(cv::CAP_PROP_AUTOFOCUS, 0);
            std::cout << "Autofocus disabled " << std::endl;
        }

        m_run_thread = true;
        m_thread = std::thread(std::bind(&OpenCVCameraStreamer::thread_job,this));
    }

    /*!
     * \fn void decodeImage(cv::Mat & img)
     * \brief decode streamed image
     * \param[out] img : decoded image
     */
    void decodeImage(cv::Mat & img) override {
        if (m_capture_dirty || !m_cap_thread) {
            m_capture_dirty = false;
            createCapture();
        }
        if (!m_cap_thread) return;

        // The capture thread continuously grabs frames. OpenCV VideoCapture
        // cannot safely perform grab() and retrieve() concurrently, so both
        // operations share the same lock rather than a busy-wait state flag.
        {
            std::lock_guard<std::mutex> guard(m_capture_mutex);
            m_cap_thread->retrieve(img);
        }
        if (!img.empty() && d_colorSpaceConvert.getValue()) {
            cvtColor(img,img,d_colorSpaceConvert.getValue());
        }
    }

private:
    void thread_job() {
        while (m_run_thread) {
            bool grabbed = false;
            {
                std::lock_guard<std::mutex> guard(m_capture_mutex);
                if (m_cap_thread) grabbed = m_cap_thread->grab();
            }
            if (!grabbed) std::this_thread::sleep_for(std::chrono::milliseconds(5));
        }
    }

    std::thread m_thread;
    std::atomic_bool m_run_thread;
    std::mutex m_capture_mutex;
    cv::VideoCapture *m_cap_thread;
    std::atomic_bool m_capture_dirty = true;
};

// The historical optimized streamer used the same camera contract. The
// current implementation already performs capture on a dedicated thread, so
// retain the serialized name as an explicit equivalent component.
class OpenCVCameraStreamer_Optim final : public OpenCVCameraStreamer {
public:
    static const char* getDescription() {
        return "Compatibility name for the threaded OpenCV camera streamer.";
    }
};

}
