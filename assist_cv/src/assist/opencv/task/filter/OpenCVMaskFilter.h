#pragma once

#include <assist/opencv/task/BaseOpenCVStreamer.h>
#include <assist/opencv/task/BaseOpenCVFilter.h>

#include <opencv2/highgui.hpp>

#include <opencv2/opencv.hpp>
#include <assist/core/ObjectFactory.h>
#include <stdexcept>

namespace assist::opencv::filter {

/*!
* \class OpenCVImageMaskFilter
* \brief masks input color from image
*/
class OpenCVImageMaskFilter : public BaseOpenCVFilter {
public:
    static const char* getDescription() {
        return "Retain pixels matching a chosen color in a reference mask image and replace the others.";
    }

	
    core::Params<Vec4i> p_color;
    core::Params<Vec4i> p_colorReplace;

    core::DataLinkIn<OpenCVImageData> d_mask;

	/*!
	* \fn OpenCVImageMaskFilter () 
	* \brief Constructor
	*/
	OpenCVImageMaskFilter()
    : p_color(_init(Vec4i(255,255,255,255), "color", "Reference color to select in the mask image (R,G,B,A)"))
    , p_colorReplace(_init(Vec4i(0,0,0,255), "colorReplace", "Color applied to pixels outside the selected mask regions (R,G,B,A)"))
    , d_mask(_init("mask", "Reference mask image; width and height must match the input"))	{
        addRequirementsConnected({&d_mask});
        addInputModification({&d_mask,&p_color,&p_colorReplace});
    }
    ~OpenCVImageMaskFilter() override {
        get_modification_policy().delInput(&d_mask);
        get_modification_policy().delInput(&p_color);
        get_modification_policy().delInput(&p_colorReplace);
    }


	/**
	* \fn void apply(const cv::Mat & imageFrom,cv::Mat & imageDest)
	* \brief apply filtering on image
	* \param[in] imageFrom : image to filter
	* \param[out] imageDest : filtered image
	*/
	void apply(const cv::Mat & imageFrom, cv::Mat & imageDest) override {
        // Works with both grayscale Canny masks and BGR/BGRA masks.
        const cv::Mat & maskSource = d_mask.getValue().asCVMat();
        if (imageFrom.empty()) {
            imageDest.release();
            return;
        }
        cv::Mat mask;
        if (!maskSource.empty() && maskSource.depth() != CV_8U)
            maskSource.convertTo(mask, CV_8U);
        else
            mask = maskSource;

        imageFrom.copyTo(imageDest);
        if (imageDest.depth() != CV_8U)
            imageDest.convertTo(imageDest, CV_8U);

        const Vec4i selection = p_color.getValue();
        const Vec4i replacement = p_colorReplace.getValue();
        const int channels = imageDest.channels();
        if (channels != 1 && channels != 3 && channels != 4)
            throw std::runtime_error("OpenCVImageMaskFilter expects 1, 3 or 4 channel image input");
        if (!mask.empty() && mask.channels() != 1 && mask.channels() != 3 && mask.channels() != 4)
            throw std::runtime_error("OpenCVImageMaskFilter expects a 1, 3 or 4 channel mask");

        for (int y = 0; y < imageDest.rows; ++y) {
            unsigned char * target = imageDest.ptr<unsigned char>(y);
            const unsigned char * pixelMask = (!mask.empty() && y < mask.rows)
                                                   ? mask.ptr<unsigned char>(y) : nullptr;
            for (int x = 0; x < imageDest.cols; ++x) {
                bool selected = false;
                if (pixelMask && x < mask.cols) {
                    const int mChannels = mask.channels();
                    const unsigned char * m = pixelMask + x * mChannels;
                    selected = mChannels == 1
                                   ? (m[0] == selection[0])
                                   : (m[2] == selection[0] &&
                                      m[1] == selection[1] &&
                                      m[0] == selection[2]);
                }
                if (!selected) {
                    unsigned char * dest = target + x * channels;
                    if (channels == 1) {
                        dest[0] = cv::saturate_cast<unsigned char>(replacement[0]);
                    } else {
                        dest[0] = cv::saturate_cast<unsigned char>(replacement[2]);
                        dest[1] = cv::saturate_cast<unsigned char>(replacement[1]);
                        dest[2] = cv::saturate_cast<unsigned char>(replacement[0]);
                        if (channels == 4)
                            dest[3] = cv::saturate_cast<unsigned char>(replacement[3]);
                    }
                }
            }
        }
    }
};

}
