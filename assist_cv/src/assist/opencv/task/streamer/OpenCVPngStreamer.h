#pragma once

#include <assist/core/helper/FileRepository.h>
#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/type/RangeData.h>
#include <assist/core/type/DataListOption.h>
#include <assist/core/components/RTScheduler.h>
#include <assist/core/type/DataListOption.h>
#include <assist/core/type/Vec.h>

#include <opencv2/opencv.hpp>

#include <assist/image/data/ImageData.h>
#include <assist/image/data/ProjectionTypes.h>
#include <assist/opencv/data/OpenCVImageData.h>

#include <filesystem>

#include <iostream>
#include <filesystem>
#include <opencv2/opencv.hpp>

#include "assist/opencv/task/BaseOpenCVStreamer.h"

namespace fs = std::filesystem;

namespace assist::opencv::streamer {

/*!
* \class OpenCVPngStreamer
* \brief Streams PNG files. inherits from OpenCVPngStreamer, a generic class for image streaming
*/
class OpenCVPngStreamer : public BaseOpenCVStreamer {
public:

    core::DataLinkIn<std::string> d_directoryname;
    core::Params<Vec2u> d_seqImage;
    core::Params<Vec2u> d_extremum;
    core::DataLinkIn<std::string> d_file;

    /*!
    * \fn OpenCVPngStreamer ()
    * \brief Class constructor
    */
    OpenCVPngStreamer()
        : d_directoryname(initLink(&d_directoryname, "directory","Directory name"))
        , d_seqImage(initParams(&d_seqImage,Vec2u(0,0), "seqImage", "image sequence"))
        , d_extremum(initParams(&d_extremum,Vec2u(0,0), "extremum", "Min and max of image sequence"))
        , d_file(initLink(&d_file,"file", "Current Filename "))
    {

        number_of_png_file = 0;
        index = 0;
        initialisation = true;
        use_seq_image = false;

        installTask("update",std::bind(&OpenCVPngStreamer::update,this,std::placeholders::_1))
                .addRequirements(core::TaskRequirement_Connected::create({&d_directoryname,&d_image,&d_file}))
                .addInputs(core::TaskInput_OnSignal::create({&d_scheduler}))
                .addInputs(core::TaskInput_OnTaskValidation::create())
                ;
        installTask("update_seq_image",std::bind(&OpenCVPngStreamer::update_seq_image,this,std::placeholders::_1))
                .addInputs(core::TaskInput_OnAnyEvent::create({&d_seqImage}))
                .addInputs(core::TaskInput_OnTaskValidation::create())
                ;
    }
    bool startsWith(const std::string& str, const std::string& prefix) {
        return str.rfind(prefix, 0) == 0; // str.rfind(prefix, 0) returns 0 if prefix is at the start of str
    }

    template <typename T>
    void sortVectors(std::vector<int>& keys, std::vector<T>& data) {
        if (keys.size() != data.size()) {
            std::cerr << "Error: Key and data vectors must have the same size." << std::endl;
            return;
        }

        std::vector<int> indices(keys.size());
        for (size_t i = 0; i < indices.size(); ++i) {
            indices[i] = i;
        }

        std::sort(indices.begin(), indices.end(), [&](int a, int b) {
            return keys[a] < keys[b];
        });

        std::vector<int> tempKeys(keys.size());
        std::vector<T> tempData(data.size());

        for (size_t i = 0; i < indices.size(); ++i) {
            tempKeys[i] = keys[indices[i]];
            tempData[i] = data[indices[i]];
        }

        keys = tempKeys;
        data = tempData;
    }

    virtual void update_seq_image(core::TaskEvent *) {
        seq_image = d_seqImage.getValue();
        if((seq_image[0]!=0 or seq_image[1]!=0) and not(seq_image[0]>seq_image[1]) and (not(seq_image[0]<d_extremum.getValue()[0]) and not(seq_image[0]<d_extremum.getValue()[0]))){
            initialisation = true;
            use_seq_image = true;
            list_image_out_index.clear();
            list_image_out.clear();
            list_image_out_name.clear();
            index = 0;
        }
        else{
            use_seq_image = false;
        }
    }

    void decodeImage(cv::Mat & image_out) override {
        std::string folderPath = d_directoryname.getValue();
        if(fs::is_directory(folderPath)){
            if(not d_file.getValue().empty()){
                if(initialisation){
                    for (const auto& entry : fs::directory_iterator(folderPath)) {
                        if (entry.is_regular_file() && entry.path().extension() == ".png") {
                            number_of_png_file++;
                        }
                    }
                    initialisation = false;
                    list_image_type = true;

                    for (const auto& entry : fs::directory_iterator(folderPath)) {
                        if (entry.is_regular_file() && entry.path().extension() == ".png") {
                            std::string filename = entry.path().filename().string();
                            if (startsWith(filename, d_file.getValue())) {
                                size_t startPos = filename.find(d_file.getValue()) + std::string(d_file.getValue()).size();
                                std::string numberStr = filename.substr(startPos);
                                unsigned int number = 0;
                                number = std::stoi(numberStr);

                                if(use_seq_image){
                                    if((not(seq_image[0]>number)) and (not(seq_image[1]<number))){
                                        if(number_of_png_file>1000){
                                            list_image_out_name.push_back(filename);
                                        }
                                        else{
                                            cv::Mat image = cv::imread(entry.path(), cv::IMREAD_COLOR);
                                            cv::Mat rgbImage;
                                            cv::cvtColor(image, rgbImage, cv::COLOR_BGR2RGB);
                                            OpenCVImageData img;
                                            img.asCVMat() = rgbImage;
                                            list_image_out.push_back(img);
                                        }
                                        list_image_out_index.push_back(number);
                                    }
                                }
                                else{
                                    if(number_of_png_file>1000){
                                        list_image_out_name.push_back(filename);
                                    }
                                    else{
                                        cv::Mat image = cv::imread(entry.path(), cv::IMREAD_COLOR);
                                        cv::Mat rgbImage;
                                        cv::cvtColor(image, rgbImage, cv::COLOR_BGR2RGB);
                                        OpenCVImageData img;
                                        img.asCVMat() = rgbImage;
                                        list_image_out.push_back(img);
                                    }
                                    list_image_out_index.push_back(number);
                                }
                            }
                        }
                    }

                    if(number_of_png_file>1000){
                        sortVectors(list_image_out_index,list_image_out_name);
                        if(not use_seq_image){
                            d_extremum.setValue(Vec2u(list_image_out_index[0],list_image_out_index[list_image_out_index.size()-1]));
                        }
                    }
                    else{
                        sortVectors(list_image_out_index,list_image_out);
                        if(not use_seq_image){
                            d_extremum.setValue(Vec2u(list_image_out_index[0],list_image_out_index[list_image_out_index.size()-1]));
                        }
                        std::cout << "Size index : " << list_image_out_index.size() << std::endl;
                        std::cout << "Size img : " << list_image_out.size() << std::endl;
                    }

                }
                else{
                    if(number_of_png_file>1000){
                        std::string filename = list_image_out_name[index];
                        cv::Mat image = cv::imread(filename, cv::IMREAD_COLOR);
                        cv::Mat rgbImage;
                        cv::cvtColor(image, rgbImage, cv::COLOR_BGR2RGB);
                        image_out = rgbImage;
                        index++;
                        if(index==list_image_out.size()){
                            index=0;
                        }
                    }
                    else{
                        image_out = list_image_out[index].asCVMat();
                        index++;
                        if(index==list_image_out.size()){
                            index=0;
                        }
                    }
                }
            }
        }
        else{
            std::cerr << "Directory name is incorrect" << std::endl;
        }
    }

private :
    std::vector<OpenCVImageData> list_image_out;
    std::vector<std::string> list_image_out_name;
    std::vector<int> list_image_out_index;
    int number_of_png_file;
    bool list_image_type; // true if it is a list or string
    size_t index;
    bool initialisation;
    bool use_seq_image;
    Vec2u seq_image;

protected:
    std::vector<std::string> m_path;



};

}
