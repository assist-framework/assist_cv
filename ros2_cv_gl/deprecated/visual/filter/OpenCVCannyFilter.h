#pragma once

#include <opencvplugin/BaseOpenCVFilter.h>

#include <opencv2/highgui.hpp>

#include <opencv2/opencv.hpp>
#include <sofa/core/ObjectFactory.h>

namespace sofa {

namespace opencvplugin {

namespace filter {

/*!
* \class OpenCVCannyFilter
* \brief Canny edge detection component
*/
class OpenCVCannyFilter : public BaseOpenCVFilter {
public:
	SOFA_CLASS(OpenCVCannyFilter,BaseOpenCVFilter);

	Data<TrackBar2> d_cannyRangeThreshold;
    core::objectmodel::DataCallback c_cannyRangeThreshold;

	/*!
	* \fn OpenCVCannyFilter ()
	* \brief Constructor
	*/
	OpenCVCannyFilter()
	: d_cannyRangeThreshold(initData(&d_cannyRangeThreshold,TrackBar2(type::Vector2(80,250)), "range", "range of canny filter"))	{
        c_cannyRangeThreshold.addInput(&d_cannyRangeThreshold);
        c_cannyRangeThreshold.addCallback(std::bind(&OpenCVCannyFilter::update,this));
	}

	/*!
	* \fn void apply(const cv::Mat & imageFrom,cv::Mat & imageDest)
	* \brief apply filtering on image
	* \param[in] imageFrom : image to filter
	* \param[out] imageDest : filtered image
	*/
	void apply(const cv::Mat & imageFrom,cv::Mat & imageDest) {
		copyToGray(imageFrom,imageDest);
		cv::Canny( imageDest, imageDest, d_cannyRangeThreshold.getValue()[0], d_cannyRangeThreshold.getValue()[1]);
	}
};

}

}

}
