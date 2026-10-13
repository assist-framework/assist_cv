#pragma once

#include <assist/opencv/task/BaseOpenCVFilter.h>
#include <assist/core/ObjectFactory.h>

#include <opencv2/highgui.hpp>

#include <opencv2/opencv.hpp>

namespace assist::opencv::filter {

/*!
* \class OpenCVSobelFilter
* \brief Apply Sobel's filter to approximate an image derivative
*/
class OpenCVSobelFilter : public BaseOpenCVFilter {
public:
    static const char* getDescription() {
        return "Find image intensity gradients using the Sobel operator.";
    }


    /*!
	* \fn void apply(const cv::Mat & imageFrom,cv::Mat & imageDest)
	* \brief 'apply' method implementation of virtual 'apply' method in BaseOpenCVFilter
	* \param[in] imageFrom : type cv::Mat, is the image to filter
	* \param[out] imageDest : type cv::Mat, is the filtered image
	*/
	void apply(const cv::Mat & imageFrom,cv::Mat & imageDest) override {
		copyToGray(imageFrom,imageDest);

		//    / Canny detector
		/// Generate grad_x and grad_y
		cv::Mat grad_x, grad_y;
		cv::Mat abs_grad_x, abs_grad_y;

		int scale = 1;
		int delta = 0;
		int ddepth = CV_16S;

		/// Gradient X
		//Scharr( src_gray, grad_x, ddepth, 1, 0, scale, delta, BORDER_DEFAULT );
		cv::Sobel( imageDest, grad_x, ddepth, 1, 0, 3, scale, delta );
		cv::convertScaleAbs( grad_x, abs_grad_x );

		/// Gradient Y
		//Scharr( src_gray, grad_y, ddepth, 0, 1, scale, delta, BORDER_DEFAULT );
		cv::Sobel( imageDest, grad_y, ddepth, 0, 1, 3, scale, delta );
		cv::convertScaleAbs( grad_y, abs_grad_y );

		/// Total Gradient (approximate)
		cv::addWeighted( abs_grad_x, 0.5, abs_grad_y, 0.5, 0, imageDest );
	}
};

}
