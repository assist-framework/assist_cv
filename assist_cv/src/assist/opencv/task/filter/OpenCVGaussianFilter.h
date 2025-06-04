#pragma once

#include <assist/opencv/task/BaseOpenCVFilter.h>

#include <opencv2/highgui.hpp>

#include <opencv2/opencv.hpp>
#include <assist/core/ObjectFactory.h>

namespace assist::opencv::filter {

/*!
* \class OpenCVGaussianFilter
* \brief Gaussian filtering component (blurs image)
*/
class OpenCVGaussianFilter : public BaseOpenCVFilter {
public:
	
    core::Params<TrackBar2> p_gaussianSize;

	/*!
	* \fn OpenCVGaussianFilter ()
	* \brief Constructor
	*/
	OpenCVGaussianFilter()
    : p_gaussianSize( initParams(&p_gaussianSize, TrackBar2(Vector2(3,3)), "winsize", "window size of the filter")) {
        m_localTask->addInput(core::TaskInput_OnParamModification::create({&p_gaussianSize}));
	}

	/**
	* @brief apply filtering on image
	* @param[in] imageFrom : image to filter
	* @param[out] imageDest : filtered image
	*/
	void apply(const cv::Mat & imageFrom,cv::Mat & imageDest) {
        int sx = p_gaussianSize.getValue()[0];
        int sy = p_gaussianSize.getValue()[1];
		if (sx%2 == 0) sx++;
		if (sy%2 == 0) sy++;

		cv::Size size(sx, sy);

		cv::GaussianBlur( imageFrom, imageDest, size, 0);
	}
};

}
