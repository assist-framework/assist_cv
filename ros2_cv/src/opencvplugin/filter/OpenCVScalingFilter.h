#pragma once

#include <opencvplugin/BaseOpenCVFilter.h>

#include <opencv2/highgui.hpp>

#include <opencv2/opencv.hpp>
#include <sofa/core/ObjectFactory.h>

namespace sofa {

namespace opencvplugin {

namespace filter {

/*!
 * \class OpenCVScalingFilter
 * \brief Class for rescaling images
 */
class OpenCVScalingFilter : public BaseOpenCVFilter {

public:
	
	SOFA_CLASS (OpenCVScalingFilter, BaseOpenCVFilter) ;
	
	Data<type::Vec2i> d_size;
	DataCallback c_size;

	/*!
	 * \fn OpenCVScalingFilter ()
	 * \brief Constructor
	 */
	OpenCVScalingFilter()
    : d_size(initData(&d_size, type::Vec2i(1, 1), "size", "this")) {
        c_size.addInput(&d_size);
        c_size.addCallback(std::bind(&OpenCVScalingFilter::update,this));
	}

	/*!
	 * \fn void apply(const cv::Mat & imageFrom,cv::Mat & imageDest
	 * \brief apply filtering on image
	 * \param[in] imageFrom : image to filter
	 * \param[out] imageDest : filtered image
	 */
	void apply(const cv::Mat & imageFrom,cv::Mat & imageDest) {
		cv::resize (
			imageFrom, 
			imageDest, 
			cv::Size(
				d_size.getValue()[0],
				d_size.getValue()[1]
			)
		);
	}
};

}

}

}
