#pragma once

#include <opencvplugin/BaseOpenCVFilter.h>
#include <opencv2/highgui.hpp>
#include <ros2/flow/data/DataFileName.h>
#include <opencv2/opencv.hpp>
#include <ros2/flow/ObjectFactory.h>

namespace ros2::opencvplugin::exporter {

/*!
 * \class OpenCVVideoExport
 * \brief exports videos
 */
class OpenCVVideoExport : public flow::BaseObject {
public:

    Data<unsigned> d_scheduler;
    Data<flow::Filename> d_filename;
    Data<image::ImageData> d_image;
    Data<double> d_fps;
    Data<unsigned> d_fpv;
    Data<Vec2f> d_size;

    DataCallback c_callback;

	OpenCVVideoExport()
    : d_scheduler(initData (&d_scheduler, "scheduler", "Scheduler launching the save"))
    , d_filename(initData (&d_filename, "filename", "Path to the saved file"))
    , d_image(initData (&d_image, "image", "Link to the image"))
    , d_fps(initData(&d_fps, 25.0, "fps", "frame rate"))
    , d_fpv(initData(&d_fpv, (unsigned) 18000, "fpv", "frame per video"))
    , d_size(initData (&d_size, Vec2f(1.0,1.0), "size", "image size"))
    , frame_count(0), vid_id (0) {
        c_callback.addInputs({&d_scheduler});
        c_callback.addCallback([=](){ save();});
	}

    virtual ~OpenCVVideoExport() {
        if (m_writer.isOpened()) m_writer.release();
    }

    void writeFrame(const cv::Mat& image) {
        if (m_size.width == image.cols && m_size.height == image.rows) m_writer << image;
        else {
            cv::Mat imgsz;
            cv::resize(image,imgsz,m_size);
            m_writer << imgsz;
        }
    }

    void openVideoWriter (const cv::Mat & image) {
        //--- INITIALIZE VIDEOWRITER
        frame_count = 0 ;

        int codec = cv::VideoWriter::fourcc('M', 'J', 'P', 'G');  // select desired codec (must be available at runtime)
        double fps = d_fps.getValue();                          // framerate of the created video stream

        std::string filename = processFileName() ;
        if (filename.empty()) {
            std::cerr << "Empty filename" << std::endl ;
            return ;
        }

        m_size = cv::Size (image.cols * d_size.getValue()[0], image.rows * d_size.getValue()[0]);

        m_writer.open(
            filename, codec, fps, m_size,
            (image.channels()!=1) // true if color else false
        );
    }

    std::string processFileName () {
        std::string
            extension = d_filename.getValue() , // starts as whole filename but ends up as extension
            delimiter = "." ;
        std::string filename = extension.substr(0, extension.find_last_of(delimiter)) ;
        extension.erase(0, extension.find_last_of(delimiter)) ;
        return filename + std::to_string(++vid_id) + extension ;
    }

    //Add new saved value on call back call
    void save() {
        const cv::Mat & image = d_image.getValue().cget<cv::Mat>();

        if (image.rows == 0 || image.cols==0) return;

        if(! m_writer.isOpened()) openVideoWriter(image);

        writeFrame(image);

        if (++frame_count >= d_fpv.getValue()) m_writer.release();
    }

private:
	//video
    cv::VideoWriter m_writer;
    cv::Size m_size;
    size_t frame_count ;
    size_t vid_id ;
};

}
