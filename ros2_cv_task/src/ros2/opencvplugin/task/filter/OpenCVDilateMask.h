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
* \class OpenCVDilateMask
* \brief dilates binarized input mask
*/
class OpenCVDilateMask : public BaseOpenCVFilter {
public:

	flow::Params<size_t> p_kernel_size;

	/*!
    * \fn OpenCVDilateMask ()
	* \brief Constructor
	*/
    OpenCVDilateMask()
    : p_kernel_size(initParams(&p_kernel_size, "kernel", "kernel size"))	{
		p_kernel_size.addCallback([=](){ notify_link();});
	}

	/*!
	* \fn void apply(const cv::Mat & imageFrom,cv::Mat & imageDest)
	* \brief apply filtering on image
	* \param[in] imageFrom : image to filter
	* \param[out] imageDest : filtered image
	*/
	void apply(const cv::Mat & imageFrom,cv::Mat & imageDest) {
        size_t k_size = p_kernel_size.getValue() ;
        cv::Mat element = cv::getStructuringElement(
            cv::MORPH_ELLIPSE,
            cv::Size( 2*k_size + 1, 2*k_size+1 ),
            cv::Point( k_size, k_size )
        );
        cv::dilate( imageFrom, imageDest, element );
	}
};

}
