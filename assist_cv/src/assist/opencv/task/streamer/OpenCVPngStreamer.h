#pragma once

#include <assist/core/helper/FileRepository.h>
#include <assist/core/model/Base.h>
#include <assist/core/model/TaskNode.h>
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

    //    Data<std::string> d_filename;
    //    Data<TrackBar> d_imageId;
    //    Data<Vec2i> d_seqImage;
    //    Data<std::string> d_file;
    //    DataCallback c_init;
    //    DataCallback c_imageId;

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
                .addInputs(core::TaskInput_OnAnyEvent::create({&d_scheduler}))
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


    //    virtual void update(core::TaskEvent *) {
    //        std::string folderPath = d_directoryname.getValue();
    //        //        OpenCVImageData image_out = d_image_out.beginEdit();
    //        if(fs::is_directory(folderPath)){
    //            if(not d_file.getValue().empty()){
    //                if(initialisation){
    //                    for (const auto& entry : fs::directory_iterator(folderPath)) {
    //                        if (entry.is_regular_file() && entry.path().extension() == ".png") {
    //                            number_of_png_file++;
    //                        }
    //                    }
    //                    initialisation = false;
    //                    list_image_type = true;

    //                    for (const auto& entry : fs::directory_iterator(folderPath)) {
    //                        if (entry.is_regular_file() && entry.path().extension() == ".png") {
    //                            std::string filename = entry.path().filename().string();
    //                            if (startsWith(filename, d_file.getValue())) {
    //                                size_t startPos = filename.find(d_file.getValue()) + std::string(d_file.getValue()).size();
    //                                std::string numberStr = filename.substr(startPos);
    //                                unsigned int number = 0;
    //                                number = std::stoi(numberStr);

    //                                if(use_seq_image){
    //                                    if((not(seq_image[0]>number)) and (not(seq_image[1]<number))){
    //                                        if(number_of_png_file>1000){
    //                                            list_image_out_name.push_back(filename);
    //                                        }
    //                                        else{
    //                                            cv::Mat image = cv::imread(entry.path(), cv::IMREAD_COLOR);
    //                                            cv::Mat rgbImage;
    //                                            cv::cvtColor(image, rgbImage, cv::COLOR_BGR2RGB);
    //                                            OpenCVImageData img;
    //                                            img.asCVMat() = rgbImage;
    //                                            list_image_out.push_back(img);
    //                                        }
    //                                        list_image_out_index.push_back(number);
    //                                    }
    //                                }
    //                                else{
    //                                    if(number_of_png_file>1000){
    //                                        list_image_out_name.push_back(filename);
    //                                    }
    //                                    else{
    //                                        cv::Mat image = cv::imread(entry.path(), cv::IMREAD_COLOR);
    //                                        cv::Mat rgbImage;
    //                                        cv::cvtColor(image, rgbImage, cv::COLOR_BGR2RGB);
    //                                        OpenCVImageData img;
    //                                        img.asCVMat() = rgbImage;
    //                                        list_image_out.push_back(img);
    //                                    }
    //                                    list_image_out_index.push_back(number);
    //                                }
    //                            }
    //                        }
    //                    }

    //                    if(number_of_png_file>1000){
    //                        sortVectors(list_image_out_index,list_image_out_name);
    //                        if(not use_seq_image){
    //                            d_extremum.setValue(Vec2u(list_image_out_index[0],list_image_out_index[list_image_out_index.size()-1]));
    //                        }
    //                    }
    //                    else{
    //                        sortVectors(list_image_out_index,list_image_out);
    //                        if(not use_seq_image){
    //                            d_extremum.setValue(Vec2u(list_image_out_index[0],list_image_out_index[list_image_out_index.size()-1]));
    //                        }
    //                    }

    //                }
    //                else{
    //                    if(number_of_png_file>1000){
    //                        std::string filename = list_image_out_name[index];
    //                        cv::Mat image = cv::imread(filename, cv::IMREAD_COLOR);
    //                        cv::Mat rgbImage;
    //                        cv::cvtColor(image, rgbImage, cv::COLOR_BGR2RGB);
    //                        OpenCVImageData img;
    //                        img.asCVMat() = rgbImage;
    //                        //                        d_image_out.setValue(img);
    //                        //                        d_image_out.endEdit();
    //                        index++;
    //                        if(index==list_image_out.size()){
    //                            index=0;
    //                        }
    //                    }
    //                    else{
    //                        OpenCVImageData img = list_image_out[index];
    //                        //                        d_image_out.setValue(img);
    //                        //                        d_image_out.endEdit();
    //                        index++;
    //                        if(index==list_image_out.size()){
    //                            index=0;
    //                        }
    //                    }
    //                }
    //            }
    //        }
    //        else{
    //            std::cerr << "Directory name is incorrect" << std::endl;
    //        }
    //    }

    //    void decodeImage(cv::Mat & img);

    /*!
            * \fn void setImagePath ()
            * \brief sets image path to d_imageId index in m_path list and decodes image
            */
    //    void setImagePath() {
    //        if (d_imageId.getValue() >= m_path.size()) return;

    //        d_file.setValue(m_path[d_imageId.getValue()]);
    //        cv::Mat & image = d_image.beginEdit<cv::Mat>();
    //        decodeImage(image);
    //        d_image.endEdit();
    //    }

    /*!
            * \fn void grabImage ()
            * \brief increments the image id to grab which activates 'setImagePath' callback
            */
    //    void grabImage() {
    //        if (d_imageId.beginEdit()->inc())
    //            d_imageId.endEdit();
    //    }


    //    /*!
    //    * \fn void getImageAt ()
    //    * \brief get an image at the i-th index (without changing d_imageId)
    //    */
    //    void getImageAt(const unsigned int& i, cv::Mat & image) {
    //        const std::string& previousFile = d_file.getValue();
    //        if(i < m_path.size())
    //        {
    //            d_file.setValue(m_path[i]);
    //            decodeImage(image);
    //            d_image.endEdit();
    //        }
    //        d_file.setValue(previousFile);
    //    }

    /*!
            * \fn void getImageAt ()
            * \brief get an image at the i-th index (without changing d_imageId)
            */
    //    size_t getNbImages() const {
    //        return m_path.size();
    //    }

    /*!
            * \fn void computeImagePath()
            * \brief gets a list of image paths, called by init (filename and vec2i_sequence callback func)
            */
    //    void computeImagePath() {
    //        //d_seqImage is always void (0, 0) at first call and provokes a seg fault
    //        //m_path needs to contain at least one element
    //        m_path.clear();

    //        if (d_seqImage.getValue()[0] == 0 && d_seqImage.getValue()[1] == 0) {
    //            d_imageId.beginEdit()->setInterval(0,0,1);
    //            d_imageId.endEdit();
    //            return ;
    //        }

    //        std::string filename = d_filename.getValue();

    //        size_t posqm = filename.find(std::string("?"));

    //        if (posqm == std::string::npos) {
    //            //No ? in the filename ==> we return the filename

    //            if (core::helper::FileRepository::isDirectory(filename)) {
    //                std::vector<std::string> fn;
    //                core::helper::FileRepository::listDirectory(filename,fn);
    //                for (unsigned i=0;i<fn.size();i++) {
    //                    m_path.push_back(filename+"/"+fn[i]);
    //                }
    //            } else {
    //                std::string name = core::helper::FileRepository::getFullPath(filename);
    //                if (! name.empty()) m_path.push_back(name);
    //            }
    //        } else {
    //            // We need to replace the ?? by the corresponding numbers in the sequence

    //            size_t endqm = posqm;
    //            while (filename[endqm]=='?') endqm++;

    //            std::string begin=filename.substr(0,posqm);
    //            std::string end=filename.substr(endqm,filename.length());

    //            int pad = endqm - posqm;

    //            for (int id=d_seqImage.getValue()[0];id<d_seqImage.getValue()[1];id++) {

    //                std::string padedNumber = std::to_string (id) ; // And append zeros
    //                padedNumber = std::string (pad-padedNumber.length(), '0') + padedNumber ;

    //                std::string name = core::helper::FileRepository::getFullPath(begin + padedNumber + end);
    //                if (! name.empty()) m_path.push_back(name);
    //            }
    //        }
    //        std::sort (m_path.begin(), m_path.end()) ;
    //        d_imageId.beginEdit()->setInterval(0,m_path.size(),1);
    //        d_imageId.endEdit(); // callback setImagePath
    //    }

protected:
    std::vector<std::string> m_path;



};

}
