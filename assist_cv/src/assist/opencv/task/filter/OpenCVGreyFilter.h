#pragma once

#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/model/Base.h>
#include <opencv2/calib3d.hpp>
#include <chrono>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/model/Base.h>
#include <opencv2/calib3d.hpp>
#include <assist/core/type/Mat.h>
#include <assist/core/type/Vec.h>
#include <assist/opencv/data/OpenCVImageData.h>

#include <assist/opencv/task/BaseOpenCVFilter.h>
#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>
#include <assist/core/ObjectFactory.h>

namespace assist::opencv::filter {


class OpenCVGreyFilter : public BaseOpenCVFilter {
public:
    static const char* getDescription() {
        return "Convert to grayscale, optionally invert or normalize intensity, and optionally expand grayscale to three channels.";
    }


    core::Params<bool> d_normalization;
    core::Params<bool> d_inverse;
    core::Params<bool> d_color;

    /*!
     * \fn OpenCVCropImage()
     * \brief Basic constructor
     *
     */
    OpenCVGreyFilter()
        : d_normalization(_init(false, "Normalization", "Rescale selected grayscale output by its minimum and maximum intensity"))
        , d_inverse(_init(false, "Inverse", "Invert grayscale intensities before optional normalization"))
        , d_color(_init(false, "Color", "For a single-channel input only, expand the result to a 3-channel BGR image"))
    {
        addInputModification({&d_normalization,&d_inverse,&d_color});

        m_connected = true;
    }
    ~OpenCVGreyFilter() override {
        get_modification_policy().delInput(&d_normalization);
        get_modification_policy().delInput(&d_inverse);
        get_modification_policy().delInput(&d_color);
    }


    void apply(const cv::Mat & image,cv::Mat & image_out) override{

        cv::Mat gray_image;
        gray_image.convertTo(gray_image, CV_64F);
        if(image.empty()){
            if(m_connected)
            {
                m_connected = false;
                std::cout <<"Error : OpenCVGreyFilter input image is empty" << std::endl;
            }
            image_out = image;
        }
        else {

            if (image.channels() == 3) {
                cv::cvtColor(image, gray_image, cv::COLOR_BGR2GRAY);
                cv::Mat image_gray_invert;
                cv::Mat image_gray_invert_normalization;
                cv::Mat image_gray_normalization;
                cv::bitwise_not(gray_image, image_gray_invert);
                double minVal, maxVal;
                cv::minMaxLoc(image_gray_invert, &minVal, &maxVal);
                image_gray_invert.convertTo(image_gray_invert_normalization, CV_8U, 255.0 / (maxVal - minVal), -minVal * 255.0 / (maxVal - minVal));
                cv::minMaxLoc(gray_image, &minVal, &maxVal);
                gray_image.convertTo(image_gray_normalization, CV_8U, 255.0 / (maxVal - minVal), -minVal * 255.0 / (maxVal - minVal));
                if(d_inverse.getValue()){
                    if(d_normalization.getValue()){
                        image_out = image_gray_invert_normalization;
                    }
                    else{
                        image_out = image_gray_invert;
                    }
                }
                else{
                    if(d_normalization.getValue()){
                        image_out = image_gray_normalization;
                    }
                    else{
                        image_out= gray_image;
                    }
                }
            }
            else if(image.channels() == 1){
                gray_image = image;
                cv::Mat image_gray_invert;
                cv::Mat image_gray_invert_normalization;
                cv::Mat image_gray_normalization;
                cv::bitwise_not(gray_image, image_gray_invert);
                double minVal, maxVal;
                cv::minMaxLoc(image_gray_invert, &minVal, &maxVal);
                image_gray_invert.convertTo(image_gray_invert_normalization, CV_8U, 255.0 / (maxVal - minVal), -minVal * 255.0 / (maxVal - minVal));
                cv::minMaxLoc(gray_image, &minVal, &maxVal);
                gray_image.convertTo(image_gray_normalization, CV_8U, 255.0 / (maxVal - minVal), -minVal * 255.0 / (maxVal - minVal));
                if(d_inverse.getValue()){
                    if(d_normalization.getValue()){
                        image_out = image_gray_invert_normalization;
                    }
                    else{
                        image_out = image_gray_invert;
                    }
                }
                else{
                    if(d_normalization.getValue()){
                        image_out = image_gray_normalization;
                    }
                    else{
                        image_out= gray_image;
                    }
                }
                if(d_color.getValue()){
                    cv::cvtColor(image_out, image_out, cv::COLOR_GRAY2BGR);
                }
            }
            else {
                if(m_connected)
                {
                    int imgType = image.type();
                    std::string imgTypeString = getImageType(imgType);
                    std::cout << "The image is not in BGR format" << std::endl;
                    std::cout << "Image type: " << imgTypeString << std::endl;
                    m_connected = false;
                }
            }
        }
    }

    void connection(){
        m_connected = true;
    }

    std::string getImageType(int number) {
        int imgTypeInt = number % 8;
        std::string imgTypeString;

        switch (imgTypeInt) {
        case 0: imgTypeString = "8U"; break;
        case 1: imgTypeString = "8S"; break;
        case 2: imgTypeString = "16U"; break;
        case 3: imgTypeString = "16S"; break;
        case 4: imgTypeString = "32S"; break;
        case 5: imgTypeString = "32F"; break;
        case 6: imgTypeString = "64F"; break;
        default: imgTypeString = "User"; break;
        }

        int channels = (number / 8) + 1;
        std::stringstream type;
        type << "CV_" << imgTypeString << "C" << channels;

        return type.str();
    }

private:
    bool m_connected;
};
}

