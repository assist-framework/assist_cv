#pragma once

#include <opencvplugin/BaseOpenCVStreamer.h>
#include <stdio.h>
#include <string>
#include <sofa/core/objectmodel/DataFileName.h>
#include <thread>

namespace sofa {

namespace opencvplugin {

namespace streamer {

/*!
* \class OpenCVVideoStreamer
* \brief class that streams images from a video file
*/
class OpenCVVideoStreamer : public BaseOpenCVStreamer {
public:
	SOFA_CLASS(OpenCVVideoStreamer,BaseOpenCVStreamer);

    Data<TrackBar> d_imageId;
	sofa::core::objectmodel::DataFileName d_filename;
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

}

}
