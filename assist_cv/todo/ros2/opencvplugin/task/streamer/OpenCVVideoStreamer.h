#pragma once

#include <opencv/BaseOpenCVStreamer.h>
#include <stdio.h>
#include <string>
#include <assist/core/data/DataFileName.h>
#include <thread>
#define cimg_use_opencv //To be able to use capture from camera in cimg

namespace assist::opencv::streamer {

/*!
* \class OpenCVVideoStreamer
* \brief class that streams images from a video file
*/
class OpenCVVideoStreamer : public BaseOpenCVStreamer {
public:

    Data<TrackBar> d_imageId;
    Data<core::Filename> d_filename;
    DataCallback c_setImage;
    DataCallback c_changeFile;

	OpenCVVideoStreamer();

	~OpenCVVideoStreamer();

	void grabImage();

    void decodeImage(cv::Mat & /*img*/);

    const std::string & getFilename() {
        return m_filename;
    }

    void setSize(unsigned size);

    void deleteThread();

protected:
    void setImage();

    void resetVideo();

    void changeFile();

    cv::VideoCapture * m_cap;
	unsigned m_imageId;
    std::thread* m_thread;
    std::string m_filename;

};

}
