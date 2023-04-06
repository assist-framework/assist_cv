#pragma once


#include <assist/opencv/task/BaseOpenCVFilter.h>

#include <assist/opencv/data/OpenCVImageData.h>
#include <assist/core/model/TaskNode.h>
#include <assist/core/type/Vec.h>
#include <assist/core/type/RangeData.h>
#include <assist/core/ObjectFactory.h>
#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>

namespace assist::opencv {

/*!
* \class OpenCVThresholdFilter
* \brief Filter depending on the value and type of thresholding
*/
class OpenCVThresholdFilter : public BaseOpenCVFilter {
public:

	core::Params<TrackBar> p_threshold_value;
	core::Params<TrackBar> p_threshold_type;

	/*!
	* \fn OpenCVThresholdFilter () 
	* \brief Constructor
	*/
	OpenCVThresholdFilter()
    : p_threshold_value( initParams(&p_threshold_value,TrackBar(0), "value", "threshold value"))
    , p_threshold_type( initParams(&p_threshold_type,TrackBar(3,4), "threshold_type", "threshold type"))
    {
        m_task = installTask({ &d_imageIn,}, std::bind(&BaseOpenCVFilter::execute,this))
                .setPolicy<core::TaskPolicy_Required>(std::list<core::BaseDataLink*>{&d_imageOut});

		p_threshold_value.addCallback([=](){ m_task.execute();});
		p_threshold_type.addCallback([=](){ m_task.execute();});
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
    core::TaskNode::LocalTask::SPtr m_task;

};

}
