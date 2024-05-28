#pragma once

#include "assist/core/model/TaskNode.h"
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
#include <assist/utils/data/Button.h>

namespace assist::opencv::recorder {


/*!
 * \class OpenCVVideoRecorder
 * \brief Abstract class for streaming images from different sources
 */
class OpenCVVideoRecorder : public core::TaskNode {
public:

    SignalIn<core::RTEvent> d_scheduler;
    core::DataLinkIn<OpenCVImageData> d_image_in;
    core::DataLinkIn<std::string> d_filename;
    core::DataLinkIn<utils::Button> d_button_save;

    int save_compte = -1;
    bool isrecording = false;
    std::vector<cv::Mat> list_image;
    std::chrono::high_resolution_clock::time_point start;
    std::chrono::high_resolution_clock::time_point end;

    void createVideoFromImages(const std::vector<cv::Mat>& images, const std::string& outputVideoPath, int fps, int codec = cv::VideoWriter::fourcc('M', 'J', 'P', 'G'))
    {
        if (images.empty()) {
            std::cerr << "No images provided to create the video." << std::endl;
            return;
        }
        cv::Size frameSize(images[0].cols, images[0].rows);
        cv::VideoWriter videoWriter(outputVideoPath, codec, fps, frameSize, true);

        if (!videoWriter.isOpened()) {
            std::cerr << "Could not open the video file for writing." << std::endl;
            return;
        }

        for (const auto& image : images) {
            if (image.size() != frameSize) {
                std::cerr << "All images must have the same size." << std::endl;
                return;
            }
            videoWriter.write(image);
        }

        videoWriter.release();
        std::cout << "Video has been created successfully." << std::endl;
    }

    /*!
     * \fn OpenCVVideoRecorder()
     * \brief Basic constructor
     */
    OpenCVVideoRecorder()
        : d_scheduler(initLink(&d_scheduler,"scheduler", "scheduler"))
        , d_image_in(initLink(&d_image_in,"image in", "Image in"))
        , d_filename(initLink(&d_filename,"Filename", "Name of your file, example : /home/.../nameofyourimage.avi"))
        , d_button_save(initLink(&d_button_save,"Save", "Click once to begin the recording and a second time to save it"))
    {

        installTask("save",std::bind(&OpenCVVideoRecorder::save,this,std::placeholders::_1))
                .addRequirements(core::TaskRequirement_Connected::create({&d_image_in,&d_filename,&d_button_save}))
                .addInputs(core::TaskInput_OnAnyEvent::create({&d_button_save}))
                ;
        installTask("execute",std::bind(&OpenCVVideoRecorder::execute,this,std::placeholders::_1))
                .addRequirements(core::TaskRequirement_Connected::create({&d_image_in,&d_filename,&d_button_save}))
                .addInputs(core::TaskInput_OnAnyEvent::create({&d_scheduler}))
                ;
    }

    void save(core::TaskEvent *){
            save_compte++;
    }

    void execute(core::TaskEvent *){
        if(save_compte == 1){
            if(not isrecording){
                std::cout << "Begin of the recording" << std::endl;
                start = std::chrono::high_resolution_clock::now();
                isrecording = true;
            }
            OpenCVImageData image = d_image_in.getValue();
            cv::Mat image_mat = image.asCVMat();
            list_image.push_back(image_mat);
        }
        else if(save_compte == 2){
            std::cout << "End of the recording" << std::endl;
            end = std::chrono::high_resolution_clock::now();
            std::chrono::duration<double> duration = end - start;
            double fps = list_image.size()/duration.count();
            std::cout << "Duration of the video : " << duration.count() << " in s" <<std::endl;
            std::cout << "FPS of the video is : " << fps << std::endl;
            std::string fn = d_filename.getValue();
            createVideoFromImages(list_image, fn, fps);
            save_compte = 0;
        }
        else{
            list_image.clear();
            isrecording = false;
        }
    }
    /*!
     * \fn update()
     * \brief update function
     */
};
}

