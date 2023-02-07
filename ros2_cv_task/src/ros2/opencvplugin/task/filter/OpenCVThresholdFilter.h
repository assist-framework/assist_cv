#pragma once


#include <ros2/opencvplugin/task/BaseOpenCVFilter.h>

#include <ros2/opencvplugin/data/OpenCVImageData.h>
#include <ros2/flow/model/TaskNode.h>
#include <ros2/flow/type/Vec.h>
#include <ros2/flow/type/RangeData.h>
#include <ros2/flow/ObjectFactory.h>
#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>

namespace ros2::opencvplugin::filter {

/*!
* \class OpenCVThresholdFilter
* \brief Filter depending on the value and type of thresholding
*/
class OpenCVThresholdFilter : public BaseOpenCVFilter {
public:

	flow::Params<TrackBar> p_threshold_value;
	flow::Params<TrackBar> p_threshold_type;

	/*!
	* \fn OpenCVThresholdFilter () 
	* \brief Constructor
	*/
	OpenCVThresholdFilter()
    : p_threshold_value( initParams(&p_threshold_value,TrackBar(0), "value", "threshold value"))
    , p_threshold_type( initParams(&p_threshold_type,TrackBar(3,4), "threshold_type", "threshold type")) {
		p_threshold_value.addCallback([=](){ notify_link();});
		p_threshold_type.addCallback([=](){ notify_link();});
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

		cv::threshold( imageDest, imageDest, p_threshold_value.getValue(), max_BINARY_value,p_threshold_type.getValue() );
	}

};

}
