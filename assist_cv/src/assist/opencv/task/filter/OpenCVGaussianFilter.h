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
    static const char* getDescription() {
        return "Blur the input image with a Gaussian kernel of configurable width and height.";
    }

	
    core::Params<TrackBar2> p_gaussianSize;

	/*!
	* \fn OpenCVGaussianFilter ()
	* \brief Constructor
	*/
	OpenCVGaussianFilter()
    : p_gaussianSize(_init(TrackBar2(Vec2d(3,3)), "winsize", "Gaussian kernel width and height in pixels (even sizes round up to odd)")) {
        addInputModification({&p_gaussianSize});
	}

    ~OpenCVGaussianFilter() override { get_modification_policy().delInput(&p_gaussianSize); }

	/**
	* @brief apply filtering on image
	* @param[in] imageFrom : image to filter
	* @param[out] imageDest : filtered image
	*/
	void apply(const cv::Mat & imageFrom,cv::Mat & imageDest) override {
        int sx = p_gaussianSize.getValue()[0];
        int sy = p_gaussianSize.getValue()[1];
		if (sx%2 == 0) sx++;
		if (sy%2 == 0) sy++;

		cv::Size size(sx, sy);

		cv::GaussianBlur( imageFrom, imageDest, size, 0);
	}
};

}
