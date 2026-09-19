#pragma once

#include <assist/opencv/task/BaseOpenCVFilter.h>

#include <opencv2/highgui.hpp>

#include <opencv2/opencv.hpp>
#include <assist/core/ObjectFactory.h>

namespace assist::opencv::filter {

/*!
* \class OpenCVCannyFilter
* \brief Canny edge detection component
*/
class OpenCVCannyFilter : public BaseOpenCVFilter {
public:

    core::Params<TrackBar2> d_cannyRangeThreshold;

	/*!
	* \fn OpenCVCannyFilter ()
	* \brief Constructor
	*/
	OpenCVCannyFilter()
    : d_cannyRangeThreshold(_init(TrackBar2(Vec2d(80,250)), "range", "range of canny filter")) {
        addInputModification({&d_cannyRangeThreshold});
	}

	/*!
	* \fn void apply(const cv::Mat & imageFrom,cv::Mat & imageDest)
	* \brief apply filtering on image
	* \param[in] imageFrom : image to filter
	* \param[out] imageDest : filtered image
	*/
	void apply(const cv::Mat & imageFrom,cv::Mat & imageDest) override {
		copyToGray(imageFrom,imageDest);
		cv::Canny( imageDest, imageDest, d_cannyRangeThreshold.getValue()[0], d_cannyRangeThreshold.getValue()[1]);
	}
};

}
