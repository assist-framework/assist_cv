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
        p_gaussianSize.addCallback([this]() {
            if (m_localTask->isRequirementMet())
                m_localTask->execute(NULL);
        });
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
