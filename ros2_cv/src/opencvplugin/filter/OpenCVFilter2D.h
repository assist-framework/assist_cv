#pragma once

#include <opencvplugin/BaseOpenCVFilter.h>

#include <opencv2/highgui.hpp>

#include <opencv2/opencv.hpp>
#include <sofa/core/ObjectFactory.h>

namespace sofa {

namespace opencvplugin {

namespace filter {

/*!
* \class OpenCVFilter2D
* \brief signal enhancement with convolution layer
*/
class OpenCVFilter2D : public BaseOpenCVFilter {
public:
    SOFA_CLASS(OpenCVFilter2D,BaseOpenCVFilter);

    Data<int> d_kernelSize ;

    /*!
    * \fn OpenCVFilter2D ()
	* \brief Constructor
	*/
    OpenCVFilter2D()
        : d_kernelSize (initData(&d_kernelSize, 2, "kernelsize", "size of convolution kernel"))
    {}

	/*!
	* \fn void apply(const cv::Mat & imageFrom,cv::Mat & imageDest)
    * \brief apply dft on image
	* \param[in] imageFrom : image to filter
	* \param[out] imageDest : filtered image
	*/
	void apply(const cv::Mat & imageFrom,cv::Mat & imageDest) {
        cv::Point anchor = cv::Point( -1, -1 );
        int delta = 0, ddepth = -1;
        size_t kernelSize = 2 * d_kernelSize.getValue() + 1;

        cv::Mat kernel = cv::Mat::ones(kernelSize, kernelSize, CV_32F) * -1.f/(kernelSize*kernelSize) ;
        kernel.at<float>(d_kernelSize.getValue(), d_kernelSize.getValue()) = 2.f - (1.f/kernelSize) ;

        filter2D(imageFrom, imageDest, ddepth , kernel, anchor, delta, cv::BORDER_DEFAULT );

	}
};

}

}

}
