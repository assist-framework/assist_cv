#pragma once

#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/model/Base.h>
#include <assist/core/model/TaskPolicy.h>
#include <opencv2/calib3d.hpp>
#include <assist/core/type/Mat.h>
#include <assist/core/type/Vec.h>
#include <assist/opencv/data/OpenCVImageData.h>
#include <assist/core/components/RTScheduler.h>
#include <chrono>

#include <assist/opencv/task/BaseOpenCVFilter.h>
#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>
#include <assist/core/ObjectFactory.h>

//#include <sofa/helper/system/FileRepository.h>
#include <assist/core/type/FileName.h>

#include "assist/opencv/task/BaseOpenCVStreamer.h"

#include <sys/sysinfo.h>

namespace assist::opencv::streamer {


/*!
 * \class OpenCVVideoStreamer
 * \brief Abstract class for streaming images from different sources
 */
class OpenCVVideoStreamer : public BaseOpenCVStreamer {
public:
    core::DataLinkIn<Filename> d_filename;

    /*!
     * \fn OpenCVVideoStreamer()
     * \brief Basic constructor
     */
    OpenCVVideoStreamer()
        : d_filename(initLink(&d_filename,"Filename", "Name of your file"))
    {
        isstreaming = true;
        update_filename = false;
        video_too_large = false;
        initialisation = true;

        installTask("stream",std::bind(&OpenCVVideoStreamer::stream,this,std::placeholders::_1))
                .addRequirements(core::TaskRequirement_Connected::create({&d_image,&d_filename}))
                .addInputs(core::TaskInput_OnAnyEvent::create({&d_filename}))
                ;
    }
    void stream(core::TaskEvent *){
        isstreaming = true;
        update_filename = true;
        initialisation = true;
    }

    /*!
     * \fn update()
     * \brief update function
     */

    void decodeImage(cv::Mat & image_out) override {
        cv::Mat image;
        Filename fn = d_filename.getValue();
        if(isstreaming){
            cap.open(fn);
            isstreaming = false;
        }
        if (!cap.isOpened()) {
            if(update_filename){
                update_filename = false;
                list_image.clear();
                std::cerr << "Error: Could not open video file." << std::endl;
            }
        }
        else{
            if(initialisation){
                int totalFrames = static_cast<int>(cap.get(cv::CAP_PROP_FRAME_COUNT));
                initialisation = false;
                if(totalFrames > 30000){
                    video_too_large = true;
                }
            }
            if(video_too_large){
                cap >> image;
                if(not (image.empty())){
                    image_out = image;
                }
                else{
                    cap.open(fn);
                }

            }
            else{
                cap >> image;
                if(not (image.empty())){
                    image_out = image;
                    list_image.push_back(image);
                }
                else{
                    if(i<list_image.size()){
                        image_out = list_image[i];
                        i++;
                    }
                    else{
                        i = 0;
                    }
                }
            }

        }
    }

private :
    size_t i;
    double isstreaming;
    bool update_filename;
    bool video_too_large;
    std::vector<cv::Mat> list_image;
    cv::VideoCapture cap;
    bool initialisation;
};
}
