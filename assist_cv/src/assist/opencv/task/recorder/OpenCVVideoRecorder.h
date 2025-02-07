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

#include <assist/core/type/FileName.h>
#include <assist/utils/data/Button.h>

#include <opencv2/opencv.hpp>
#include <vector>
#include <chrono>
#include <iostream>
#include <fstream>
#include <filesystem>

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
    core::Params<Vec2u> d_resolution;
    core::DataLinkIn<utils::Button> d_button_save;
    core::DataLinkIn<utils::Button> d_button_discard;

    /*!
     * \fn OpenCVVideoRecorder()
     * \brief Basic constructor
     */
    OpenCVVideoRecorder()
        : d_scheduler(initSignal(&d_scheduler,"scheduler", "scheduler"))
        , d_image_in(initLink(&d_image_in,"image in", "Image in"))
        , d_filename(initLink(&d_filename,"Filename", "Name of your file, example : /home/.../nameofyourimage.avi"))
        , d_resolution(initParams(&d_resolution,Vec2u(0,0),"resolution", "resolution of your video, {0,0} iff you don't want to change the rezolution of the image"))
        , d_button_save(initLink(&d_button_save,"Save", "Click once to begin the recording and a second time to save it"))
        , d_button_discard(initLink(&d_button_discard,"Discard", "Click to stop the record and delete it"))
    {
        save_compte = -1;
        discard_compte = 0;
        frameCount = 0;
        isrecording = false;
        discard = false;

        installTask("save",std::bind(&OpenCVVideoRecorder::save,this,std::placeholders::_1))
                .addRequirements(core::TaskRequirement_Connected::create({&d_image_in,&d_filename,&d_button_save,&d_button_discard}))
                .addInputs(core::TaskInput_OnAnyEvent::create({&d_button_save}))
                ;
        installTask("execute",std::bind(&OpenCVVideoRecorder::execute,this,std::placeholders::_1))
                .addRequirements(core::TaskRequirement_Connected::create({&d_image_in,&d_filename,&d_button_save,&d_button_discard}))
                .addInputs(core::TaskInput_OnSignal::create({&d_scheduler}))
                ;
        installTask("discard_detection",std::bind(&OpenCVVideoRecorder::discard_detection,this,std::placeholders::_1))
                .addRequirements(core::TaskRequirement_Connected::create({&d_image_in,&d_filename,&d_button_save,&d_button_discard}))
                .addInputs(core::TaskInput_OnAnyEvent::create({&d_button_discard}))
                ;
    }

    void createVideoFromImages(const std::vector<std::string>& imageFiles, const std::string& outputFilename, double fps) {
        if (imageFiles.empty()) return;

        cv::Mat firstImage = cv::imread(imageFiles[0]);
        cv::Size frameSize(firstImage.cols, firstImage.rows);
        cv::VideoWriter videoWriter(outputFilename, cv::VideoWriter::fourcc('M','J','P','G'), fps, frameSize);

        for (const auto& file : imageFiles) {
            cv::Mat frame = cv::imread(file);
            if (frame.empty()) {
                std::cerr << "Error loading image: " << file << std::endl;
                continue;
            }
            videoWriter.write(frame);
            std::filesystem::remove(file);  // Delete the image file after adding it to the video
        }
        std::cerr << "Video is save" << std::endl;
        std::cout <<  "____________________________________________________________________" << "\n" << std::endl;
    }

    void save(core::TaskEvent *){
        save_compte++;
    }

    void discard_detection(core::TaskEvent *){
        if(discard_compte!=0){
            if(isrecording){
                discard = true;
            }
        }
        else{
            discard_compte++;
        }
    }

    void execute(core::TaskEvent *){
        if(save_compte == 1){
            if(not isrecording){
                std::cout << "\n" << "____________________________________________________________________" << std::endl;
                std::cout << "Begin of the recording" << std::endl;
                start = std::chrono::high_resolution_clock::now();
                isrecording = true;
            }
            std::cout << "Phase 1" << std::endl;
            OpenCVImageData image = d_image_in.getValue();
            std::cout << "Phase 2" << std::endl;
            if(not image.empty()){
                std::cout << "Phase 3" << std::endl;
                cv::Mat image_mat = image.asCVMat();
                if(d_resolution.getValue()[0]!=0 and d_resolution.getValue()[1]!=0){
                    image_mat.resize(d_resolution.getValue()[0],d_resolution.getValue()[1]);
                }
                std::cout << "Phase 4" << std::endl;
                std::string filename = "frame_" + std::to_string(frameCount++) + ".jpg";
                cv::imwrite(filename, image_mat);
                list_image.push_back(filename);
            }
        }
        else if(save_compte == 2){
            std::cout << "End of the recording" << std::endl;
            end = std::chrono::high_resolution_clock::now();
            std::chrono::duration<double> duration = end - start;
            double fps = list_image.size() / duration.count();
            std::cout << "Duration of the video : " << duration.count() << " in s" << std::endl;
            std::cout << "FPS of the video is : " << fps << std::endl;
            std::string fn = d_filename.getValue();
            createVideoFromImages(list_image, fn, fps);
            save_compte = 0;
            list_image.clear();
            frameCount = 0;
            isrecording = false;
        }
        else{
            list_image.clear();
            isrecording = false;
        }
        if(discard){
            std::cout << "End of the recording" << std::endl;
            std::cout << "Deletion of the video" << std::endl;
            std::cout <<  "____________________________________________________________________" << "\n" << std::endl;
            save_compte = 0;
            discard = false;
            for (std::string file : list_image){
                std::filesystem::remove(file);
            }
        }
    }
private :
    int save_compte;
    int discard_compte;
    int frameCount;
    bool isrecording;
    bool discard;
    std::vector<std::string> list_image;
    std::chrono::high_resolution_clock::time_point start;
    std::chrono::high_resolution_clock::time_point end;
};
}

