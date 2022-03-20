#pragma once

#include <opencvplugin/BaseOpenCVFilter.h>

#include <opencv2/highgui.hpp>

#include <opencv2/opencv.hpp>
#include <sofa/core/ObjectFactory.h>

namespace sofa {

namespace opencvplugin {

namespace filter {

/*!
* \class OpenCVGaussianFilter
* \brief Gaussian filtering component (blurs image)
*/
class OpenCVGaussianFilter : public BaseOpenCVFilter {
public:
	
	SOFA_CLASS (OpenCVGaussianFilter, BaseOpenCVFilter) ;
	
	Data<TrackBar2> d_gaussianSize;
	DataCallback c_gaussianSize;

	/*!
	* \fn OpenCVGaussianFilter ()
	* \brief Constructor
	*/
	OpenCVGaussianFilter()
    : d_gaussianSize( initData(&d_gaussianSize, TrackBar2(type::Vector2(3,3)), "winsize", "window size of the filter")) {
        c_gaussianSize.addInput(&d_gaussianSize);
        c_gaussianSize.addCallback(std::bind(&OpenCVGaussianFilter::update,this));
	}

	/**
	* @brief apply filtering on image
	* @param[in] imageFrom : image to filter
	* @param[out] imageDest : filtered image
	*/
	void apply(const cv::Mat & imageFrom,cv::Mat & imageDest) {
		int sx = d_gaussianSize.getValue()[0];
		int sy = d_gaussianSize.getValue()[1];
		if (sx%2 == 0) sx++;
		if (sy%2 == 0) sy++;

		cv::Size size(sx, sy);

		cv::GaussianBlur( imageFrom, imageDest, size, 0);
	}
};

}

}

}
