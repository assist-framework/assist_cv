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

#include <opencv2/opencv.hpp>
#include <gdcmImageReader.h>
#include <gdcmImage.h>
#include <gdcmFileMetaInformation.h>
#include <gdcmSystem.h>
#include <gdcmAttribute.h>
#include <iostream>
#include <filesystem>
#include <gdcmDirectory.h>
#include <gdcmScanner.h>

namespace fs = std::filesystem;
namespace assist::opencv::streamer {


/*!
 * \class OpenCVDICOMStreamer
 * \brief Abstract class for streaming images from different sources
 */
class OpenCVDICOMStreamer : public core::TaskNode {
public:
    SignalIn<core::RTEvent> d_scheduler;
    core::DataLinkOut<OpenCVImageData> d_image_out;
    core::DataLinkIn<std::string> d_foldername;
    core::Params<std::vector<int>> list_size;

    int index = 0;
    bool initialisation  = true;
    std::vector<int> list_ind;
    std::vector<int> list_k;
    std::vector<std::vector<std::string>> list_image;
    cv::Size taille;
    std::vector<cv::Size> list_size_temp;
    bool isdirectory = true;

    /*!
     * \fn OpenCVDICOMStreamer()
     * \brief Basic constructor
     */
    OpenCVDICOMStreamer()
        : d_scheduler(initLink(&d_scheduler, "scheduler", "Scheduler"))
        , d_image_out(initLink(&d_image_out,"imageOut", "Image output"))
        , d_foldername(initLink(&d_foldername,"Directory", "Relative path of the directory containing the dicom files"))
        , list_size(initParams(&list_size, "Size", "Size of each image"))
    {

        installTask("update",std::bind(&OpenCVDICOMStreamer::update,this,std::placeholders::_1))
                .addRequirements(core::TaskRequirement_Connected::create({&d_image_out,&d_foldername}))
                .addInputs(core::TaskInput_OnAnyEvent::create({&d_scheduler}))
                .addInputs(core::TaskInput_OnTaskValidation::create())
                ;

        installTask("updateDirectory",std::bind(&OpenCVDICOMStreamer::updateDirectory,this,std::placeholders::_1))
                .addRequirements(core::TaskRequirement_Connected::create({&d_image_out,&d_foldername}))
                .addInputs(core::TaskInput_OnAnyEvent::create({&d_foldername}))
                .addInputs(core::TaskInput_OnTaskValidation::create())
                ;

    }
    int getInstanceNumber(const std::string &filepath) {
        gdcm::ImageReader reader;
        reader.SetFileName(filepath.c_str());
        if (!reader.Read()) {
            throw std::runtime_error("Could not read DICOM file: " + filepath);
        }

        const gdcm::DataSet &ds = reader.GetFile().GetDataSet();
        if (!ds.FindDataElement(gdcm::Tag(0x0020, 0x0013))) {
            throw std::runtime_error("InstanceNumber (0020,0013) not found in: " + filepath);
        }

        gdcm::Attribute<0x0020, 0x0013> instanceNumberAttr;
        instanceNumberAttr.Set(ds);
        return instanceNumberAttr.GetValue();
    }

    bool IsDICOMFile(const std::string& filename) {
        gdcm::Reader reader;
        reader.SetFileName(filename.c_str());
        return reader.Read();
    }

    cv::Mat dicomToMat(const std::string &filename) {

        gdcm::ImageReader reader;
        reader.SetFileName(filename.c_str());
        if (!reader.Read()) {
            std::cerr << "Could not read DICOM file: " << filename << std::endl;
            return cv::Mat();
        }

        auto a = reader.GetFile().GetHeader();
        const gdcm::Image &image = reader.GetImage();
        const unsigned int *dims = image.GetDimensions();
        const gdcm::PhotometricInterpretation &pi = image.GetPhotometricInterpretation();

        cv::Mat img(dims[1], dims[0], CV_16U); // Assuming 16-bit grayscale DICOM image

        const gdcm::DataSet &dataSet = reader.GetFile().GetDataSet();

        void *buffer = img.data;
        size_t buffer_len = img.step[0] * img.rows;

        if (!image.GetBuffer(static_cast<char *>(buffer))) {
            std::cerr << "Could not get buffer for DICOM image." << std::endl;
            return cv::Mat();
        }

        if (img.type() == CV_16U) {
            double min, max;
            cv::minMaxIdx(img, &min, &max);
            img.convertTo(img, CV_8U, 255.0 / (max - min), -min * 255.0 / (max - min));
        }

        return img;
    }

    void sortVectors(std::vector<int>& keys, std::vector<std::string>& data) {
        if (keys.size() != data.size()) {
            std::cerr << "Error: Key and data vectors must have the same size." << std::endl;
            return;
        }

        // Create vector of indices
        std::vector<int> indices(keys.size());
        for (size_t i = 0; i < indices.size(); ++i) {
            indices[i] = i;
        }

        // Sort indices based on keys
        std::sort(indices.begin(), indices.end(), [&](int a, int b) {
            return keys[a] < keys[b];
        });

        // Temporary vectors to store sorted data
        std::vector<int> tempKeys(keys.size());
        std::vector<std::string> tempData(data.size());

        // Reorder data based on sorted indices
        for (size_t i = 0; i < indices.size(); ++i) {
            tempKeys[i] = keys[indices[i]];
            tempData[i] = data[indices[i]];
        }

        // Assign sorted data back to original vectors
        keys = tempKeys;
        data = tempData;
    }

    /*!
     * \fn update()
     * \brief update function
     */

    virtual void updateDirectory(core::TaskEvent *) {
        initialisation = true;
        index = 0;
        list_ind.clear();
        list_k.clear();
        list_image.clear();
        taille = cv::Size(0,0);
        list_size_temp.clear();
        bool isdirectory = true;
    }

    virtual void update(core::TaskEvent *) {
        cv::Mat img;
        int fileCount;
        std::string folderPath = d_foldername.getValue();
        OpenCVImageData image_out = d_image_out.beginEdit();
        if (fs::is_directory(folderPath)){
            if(initialisation){
                initialisation = false;

                gdcm::Directory directory;
                directory.Load(folderPath, true);
                const gdcm::Directory::FilenamesType &filenames = directory.GetFilenames();

                gdcm::Scanner scanner;
                const gdcm::Tag tagSeriesInstanceUID(0x0020, 0x000E);
                scanner.AddTag(tagSeriesInstanceUID);

                if (!scanner.Scan(filenames))
                {
                    std::cerr << "Failed to scan the directory for Series Instance UID" << std::endl;
                }

                std::map<std::string, std::vector<std::string>> seriesMap;
                for (const auto &filename : filenames)
                {
                    if (scanner.IsKey(filename.c_str()))
                    {
                        std::string seriesUID = scanner.GetValue(filename.c_str(), tagSeriesInstanceUID);
                        seriesMap[seriesUID].push_back(filename);
                    }
                }

                fileCount = static_cast<int>(std::distance(fs::directory_iterator(folderPath), fs::directory_iterator{}));
                for (const auto &pair : seriesMap){
                    list_ind.push_back(pair.second.size());
                    list_k.push_back(0);
                    std::vector<std::string> list_image_temp;
                    std::vector<int> list_index;
                    for(auto& file : pair.second){
                        if(IsDICOMFile(file)){
                            int number = getInstanceNumber(file);
                            list_index.push_back(number);
                            list_image_temp.push_back(file);
                        }
                    }
                    sortVectors(list_index,list_image_temp);
                    list_image.push_back(list_image_temp);
                }
                std::vector<int> list_size_temporary;
                for(int i;i<list_image.size();i++){
                    cv::Mat matrix = dicomToMat(list_image[i][0]);
                    taille.width = taille.width + matrix.size().width;
                    if(taille.height<matrix.size().height){
                        taille.height = matrix.size().height;
                    }
                    list_size_temp.push_back(matrix.size());
                    list_size_temporary.push_back(matrix.size().width);
                    list_size_temporary.push_back(matrix.size().height);
                }
                list_size.setValue(list_size_temporary);
            }
            else{
                cv::Mat image;
                cv::Mat image_temp;
                cv::Mat image_concat(taille,CV_8UC1);
                int startx = 0;
                int starty = 0;
                for(int i;i<list_image.size();i++){
                    image_temp = dicomToMat(list_image[i][list_k[i]]);
                    list_k[i] = list_k[i] + 1;
                    cv::Rect roi(startx, starty, image_temp.cols, image_temp.rows);
                    image_temp.copyTo(image_concat(roi));
                    startx = startx + list_size_temp[i].width;
                    image = image_temp;
                    if(list_k[i]==list_ind[i]){
                        list_k[i] = 0;
                    }
                }
                img = image_concat;
            }
        }
        else{
            if(isdirectory){
                isdirectory = false;
                std::cerr << "Error: Path is not a directory." << std::endl;
            }
        }
        image_out.asCVMat() = img;
        d_image_out.setValue(image_out);
        d_image_out.endEdit();
    }
};
}

