#pragma once

#include <opencvplugin/BaseOpenCVFilter.h>

#include <opencv2/highgui.hpp>

#include <opencv2/opencv.hpp>
#include <sofa/core/ObjectFactory.h>

namespace sofa {

namespace opencvplugin {

namespace filter {

/*!
* \class OpenCVThresholdFilter
* \brief Filter depending on the value and type of thresholding
*/
class OpenCVThresholdFilter : public BaseOpenCVFilter {
public:

	SOFA_CLASS (OpenCVThresholdFilter, BaseOpenCVFilter) ;
	Data<TrackBar> d_threshold_value;
	Data<TrackBar> d_threshold_type;
	DataCallback c_callback;

	/*!
	* \fn OpenCVThresholdFilter () 
	* \brief Constructor
	*/
	OpenCVThresholdFilter()
    : d_threshold_value( initData(&d_threshold_value,TrackBar(0), "value", "threshold value"))
    , d_threshold_type( initData(&d_threshold_type,TrackBar(3,4), "threshold_type", "threshold type")) {
        c_callback.addInputs({&d_threshold_value,&d_threshold_type});
        c_callback.addCallback(std::bind(&OpenCVThresholdFilter::update,this));
	}

	/*!
	* \fn void apply(const cv::Mat & imageFrom,cv::Mat & imageDest)
	* \brief apply filtering on image
	* \param[in] imageFrom : image to filter
	* \param[out] imageDest : filtered image
	*/
	void apply(const cv::Mat & imageFrom,cv::Mat & imageDest) {
		copyToGray(imageFrom, imageDest);

		int const max_BINARY_value = 255;

		cv::threshold( imageDest, imageDest, d_threshold_value.getValue(), max_BINARY_value,d_threshold_type.getValue() );
	}

};

}

}

}
