#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/core/model/tasks/TaskRequirements.h>
#include <assist/core/type/Mat.h>
#include <assist/core/type/Vec.h>
#include <assist/opencv/data/OpenCVImageData.h>
#include <assist/utils/data/Button.h>
#include <opencv2/opencv.hpp>
#include <filesystem>
#include <vector>
#include <chrono>
#include <iostream>

namespace assist::opencv::recorder {

class OpenCVVideoRecorder : public core::SimpleTaskNode
                          , public core::TaskRequirement_Connected
                          , public core::TaskInput_OnAnySignal {
public:
    static const char* getDescription() {
        return "Legacy scheduler-driven video recorder with Save and Discard controls; use OpenCVVideoFileExport for continuous writing.";
    }

    core::DataLinkIn<OpenCVImageData> d_image_in;
    core::Params<std::string> d_filename;
    core::Params<Vec2u> d_resolution;
    core::Params<utils::Button> d_button_save;
    core::Params<utils::Button> d_button_discard;

    OpenCVVideoRecorder()
        : core::TaskInput_OnAnySignal("scheduler","Process a video frame on each scheduler signal")
        , d_image_in(_init("image in", "Input image for video recording"))
        , d_filename(_init("Filename", "Output video filename"))
        , d_resolution(_init(Vec2u(0,0), "resolution", "Output video width and height (0 0 keeps input size)"))
        , d_button_save(_init("Save", "Click once to start recording, second time to save video"))
        , d_button_discard(_init("Discard", "Click to cancel recording and delete current frames"))
    {
        addRequirementsConnected({&d_image_in});

        save_compte = -1;
        discard_compte = 0;
        frameCount = 0;
        isrecording = false;
        discard = false;

        d_button_save.add_callback([this]() { save(); });
        d_button_discard.add_callback([this]() { discard_detection(); });
    }

protected:
    void on_any_signal() override {
        if(save_compte == 1){
            if(!isrecording){
                std::cout << "\n____________________________________________________________________" << std::endl;
                std::cout << "Begin of the recording" << std::endl;
                start = std::chrono::high_resolution_clock::now();
                isrecording = true;
            }
            OpenCVImageData image = d_image_in.getValue();
            if(!image.empty()){
                cv::Mat image_mat = image.asCVMat();
                if(d_resolution.getValue()[0]!=0 && d_resolution.getValue()[1]!=0){
                    cv::resize(image_mat, image_mat, cv::Size(d_resolution.getValue()[0], d_resolution.getValue()[1]));
                }
                std::string filename = "frame_" + std::to_string(frameCount++) + ".jpg";
                cv::imwrite(filename, image_mat);
                list_image.push_back(filename);

                end = std::chrono::high_resolution_clock::now();
                std::chrono::duration<double> duration = end - start;
                double fps = list_image.size() / duration.count();
                std::cout << "Duration of the video: " << duration.count() << " s, FPS: " << fps << std::endl;

                std::string fn = d_filename.getValue();
                createVideoFromImages(list_image, fn, fps);
                save_compte = 0;
                list_image.clear();
                isrecording = false;
            }
        }

        if(discard){
            std::cout << "End of the recording, deleting frames..." << std::endl;
            save_compte = 0;
            discard = false;
            for(const auto & file : list_image){
                std::filesystem::remove(file);
            }
            list_image.clear();
        }
    }

private:
    void createVideoFromImages(const std::vector<std::string>& imageFiles, const std::string& outputFilename, double fps) {
        if(imageFiles.empty()) return;

        cv::Mat firstImage = cv::imread(imageFiles[0]);
        cv::Size frameSize(firstImage.cols, firstImage.rows);
        cv::VideoWriter videoWriter(outputFilename, cv::VideoWriter::fourcc('M','J','P','G'), fps, frameSize);

        for(const auto& file : imageFiles){
            cv::Mat frame = cv::imread(file);
            if(frame.empty()){
                std::cerr << "Error loading image: " << file << std::endl;
                continue;
            }
            videoWriter.write(frame);
            std::filesystem::remove(file);
        }
        std::cerr << "Video saved successfully" << std::endl;
    }

    void save(){ save_compte++; }
    void discard_detection(){ if(discard_compte++ != 0 && isrecording) discard = true; }

private:
    int save_compte = -1;
    int discard_compte = 0;
    int frameCount = 0;
    bool isrecording = false;
    bool discard = false;
    std::vector<std::string> list_image;
    std::chrono::high_resolution_clock::time_point start;
    std::chrono::high_resolution_clock::time_point end;
};

} // namespace assist::opencv::recorder
