#pragma once

#include <assist/opencv/task/BaseOpenCVFilter.h>

#include <opencv2/highgui.hpp>

#include <opencv2/opencv.hpp>
#include <assist/core/ObjectFactory.h>

namespace assist::opencv::filter {

/*!
* \class OpenCVFilter2D
* \brief Apply an edge-enhancing spatial 2D convolution (not a Fourier transform).
*/
class OpenCVFilter2D : public BaseOpenCVFilter {
public:
    static const char* getDescription() {
        return "Enhance local image detail using a configurable spatial convolution kernel.";
    }


    core::Params<int> p_kernelSize ;

    /*!
    * \fn OpenCVFilter2D ()
	* \brief Constructor
	*/
    OpenCVFilter2D()
    : p_kernelSize (_init(2, "kernelsize", "Kernel radius in pixels; actual width and height are 2*radius+1"))
    {
        addInputModification({&p_kernelSize});
    }
    ~OpenCVFilter2D() override {
        get_modification_policy().delInput(&p_kernelSize);
    }


	/*!
	* \fn void apply(const cv::Mat & imageFrom,cv::Mat & imageDest)
    * \brief apply spatial convolution to image
	* \param[in] imageFrom : image to filter
	* \param[out] imageDest : filtered image
	*/
	void apply(const cv::Mat & imageFrom,cv::Mat & imageDest) override {
        cv::Point anchor = cv::Point( -1, -1 );
        int delta = 0, ddepth = -1;
        size_t kernelSize = 2 * p_kernelSize.getValue() + 1;

        cv::Mat kernel = cv::Mat::ones(kernelSize, kernelSize, CV_32F) * -1.f/(kernelSize*kernelSize) ;
        kernel.at<float>(p_kernelSize.getValue(), p_kernelSize.getValue()) = 2.f - (1.f/kernelSize) ;

        filter2D(imageFrom, imageDest, ddepth , kernel, anchor, delta, cv::BORDER_DEFAULT );

	}
};

}
