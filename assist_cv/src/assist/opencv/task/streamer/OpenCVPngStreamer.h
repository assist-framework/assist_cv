#pragma once

#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/core/helper/FileRepository.h>
#include <assist/core/model/Base.h>
#include <assist/core/type/RangeData.h>
#include <assist/core/type/DataListOption.h>
#include <assist/core/type/Vec.h>
#include <opencv2/opencv.hpp>
#include <assist/image/data/ImageData.h>
#include <assist/image/data/ProjectionTypes.h>
#include <assist/opencv/data/OpenCVImageData.h>
#include <filesystem>
#include <iostream>

#include "assist/opencv/task/BaseOpenCVStreamer.h"

namespace fs = std::filesystem;

namespace assist::opencv::streamer {

/*!
 * \class OpenCVPngStreamer
 * \brief Streams PNG files from a directory with optional sequence filtering.
 */
class OpenCVPngStreamer : public BaseOpenCVStreamer {
public:
    static const char* getDescription() {
        return "Play a numbered PNG image sequence from a directory on scheduler updates.";
    }

    core::Params<std::string> d_directoryname;
    core::Params<Vec2u> d_seqImage;
    core::Params<Vec2u> d_extremum;
    core::Params<std::string> d_file;
    core::Params<std::string> d_filename;
    core::Params<int> d_colorSpaceConvert;
    core::Params<bool> d_acquireOnInit;

    OpenCVPngStreamer()
    : d_directoryname(_init(std::string(), "directory", "Directory name containing PNG images"))
    , d_seqImage(_init(Vec2u(0,0), "seqImage", "First and last numeric image indices to stream"))
    , d_extremum(_init(Vec2u(0,0), "extremum", "Available minimum and maximum sequence indices"))
    , d_file(_init(std::string(), "file", "Filename prefix for numbered PNG images in the directory"))
    , d_filename(_init(std::string(), "filename", "Single PNG image used by archived scenes"))
    , d_colorSpaceConvert(_init(4, "colorSpaceConvert", "OpenCV color conversion after decoding; 4 is BGR to RGB, 0 retains BGR for image-processing pipelines"))
    , d_acquireOnInit(_init(false, "acquireOnInit", "Read the first frame during explicit component initialization"))
    {
        number_of_png_file = 0;
        index = 0;
        initialisation = true;
        use_seq_image = false;

        d_seqImage.add_callback([this]() { update_seq_image(); });
    }

    void init() override {
        if (d_acquireOnInit.getValue()) on_any_signal();
    }

    void update_seq_image() {
        seq_image = d_seqImage.getValue();
        if((seq_image[0] != 0 || seq_image[1] != 0) && !(seq_image[0] > seq_image[1])
           && !(seq_image[0] < d_extremum.getValue()[0]) && !(seq_image[0] < d_extremum.getValue()[0])) {
            initialisation = true;
            use_seq_image = true;
            list_image_out_index.clear();
            list_image_out.clear();
            list_image_out_name.clear();
            index = 0;
        } else {
            use_seq_image = false;
        }
    }

    void decodeImage(cv::Mat & image_out) override {
        if (!d_filename.getValue().empty()) {
            const std::string filename = core::helper::FileRepository::getFullPath(
                d_filename.getValue());
            cv::Mat image = cv::imread(filename, cv::IMREAD_COLOR);
            if (image.empty()) return;
            if (d_colorSpaceConvert.getValue())
                cv::cvtColor(image, image_out, d_colorSpaceConvert.getValue());
            else
                image_out = image;
            return;
        }
        if (d_directoryname.getValue().empty()) return;
        std::string folderPath = core::helper::FileRepository::getFullPath(d_directoryname.getValue());
        if(!fs::is_directory(folderPath)){
            std::cerr << "Directory name is incorrect" << std::endl;
            return;
        }

        if(!d_file.getValue().empty()){
            if(initialisation){
                number_of_png_file = 0;
                for (const auto& entry : fs::directory_iterator(folderPath))
                    if (entry.is_regular_file() && entry.path().extension() == ".png")
                        number_of_png_file++;

                initialisation = false;
                list_image_type = true;

                for (const auto& entry : fs::directory_iterator(folderPath)) {
                    if(entry.is_regular_file() && entry.path().extension() == ".png") {
                        std::string filename = entry.path().filename().string();
                        if(startsWith(filename, d_file.getValue())) {
                            size_t startPos = filename.find(d_file.getValue()) + d_file.getValue().size();
                            std::string numberStr = filename.substr(startPos);
                            // Ignore PNG files with a non-numeric suffix.
                            if (numberStr.empty() || numberStr.front() < '0' || numberStr.front() > '9') continue;
                            unsigned int number = 0;
                            try { number = static_cast<unsigned int>(std::stoul(numberStr)); }
                            catch (const std::exception&) { continue; }

                            if(use_seq_image){
                                if(!(seq_image[0] > number) && !(seq_image[1] < number)) {
                                    addImageOrName(entry.path().string(), number);
                                }
                            } else {
                                addImageOrName(entry.path().string(), number);
                            }
                        }
                    }
                }

                finalizeImageList();
            } else {
                streamNextImage(image_out);
            }
        }
    }

private:
    std::vector<OpenCVImageData> list_image_out;
    std::vector<std::string> list_image_out_name;
    std::vector<int> list_image_out_index;
    int number_of_png_file;
    bool list_image_type;
    size_t index;
    bool initialisation;
    bool use_seq_image;
    Vec2u seq_image;

    bool startsWith(const std::string & str, const std::string & prefix) {
        return str.rfind(prefix, 0) == 0;
    }

    template <typename T>
    void sortVectors(std::vector<int>& keys, std::vector<T>& data) {
        if(keys.size() != data.size()) return;
        std::vector<int> indices(keys.size());
        for(size_t i = 0; i < indices.size(); ++i) indices[i] = i;
        std::sort(indices.begin(), indices.end(), [&](int a, int b){ return keys[a] < keys[b]; });
        std::vector<int> tempKeys(keys.size());
        std::vector<T> tempData(data.size());
        for(size_t i = 0; i < indices.size(); ++i) { tempKeys[i] = keys[indices[i]]; tempData[i] = data[indices[i]]; }
        keys = tempKeys; data = tempData;
    }

    void addImageOrName(const std::string & path, unsigned int number) {
        if(number_of_png_file > 1000) list_image_out_name.push_back(path);
        else {
            cv::Mat image = cv::imread(path, cv::IMREAD_COLOR);
            if (image.empty()) return;
            cv::Mat rgbImage;
            if (d_colorSpaceConvert.getValue())
                cv::cvtColor(image, rgbImage, d_colorSpaceConvert.getValue());
            else
                rgbImage = image;
            OpenCVImageData img;
            img.asCVMat() = rgbImage;
            list_image_out.push_back(img);
        }
        list_image_out_index.push_back(number);
    }

    void finalizeImageList() {
        // No matching PNG: retain an empty stream instead of accessing index[0].
        if (list_image_out_index.empty()) {
            d_extremum.setValue(Vec2u(0, 0));
            return;
        }
        index = 0;
        if(number_of_png_file > 1000) {
            sortVectors(list_image_out_index, list_image_out_name);
            if(!use_seq_image)
                d_extremum.setValue(Vec2u(list_image_out_index[0], list_image_out_index.back()));
        } else {
            sortVectors(list_image_out_index, list_image_out);
            if(!use_seq_image)
                d_extremum.setValue(Vec2u(list_image_out_index[0], list_image_out_index.back()));
        }
    }

    void streamNextImage(cv::Mat & image_out) {
        // Initialisation or sequence filtering may yield no matching images.
        if (list_image_out_index.empty()) return;
        if(number_of_png_file > 1000){
            if (list_image_out_name.empty()) return;
            std::string filename = list_image_out_name[index];
            cv::Mat image = cv::imread(filename, cv::IMREAD_COLOR);
            index = (index + 1) % list_image_out_name.size();
            if (image.empty()) return;
            cv::Mat rgbImage;
            if (d_colorSpaceConvert.getValue())
                cv::cvtColor(image, rgbImage, d_colorSpaceConvert.getValue());
            else
                rgbImage = image;
            image_out = rgbImage;
        } else {
            if (list_image_out.empty()) return;
            image_out = list_image_out[index].asCVMat();
            index = (index + 1) % list_image_out.size();
        }
    }
};

} // namespace assist::opencv::streamer
