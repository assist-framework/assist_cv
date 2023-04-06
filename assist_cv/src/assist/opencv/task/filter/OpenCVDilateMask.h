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
* \class OpenCVDilateMask
* \brief dilates binarized input mask
*/
class OpenCVDilateMask : public BaseOpenCVFilter {
public:

	core::Params<size_t> p_kernel_size;

	/*!
    * \fn OpenCVDilateMask ()
	* \brief Constructor
	*/
    OpenCVDilateMask()
    : p_kernel_size(initParams(&p_kernel_size, "kernel", "kernel size"))	{

        m_task = installTask({ &d_imageIn,}, std::bind(&BaseOpenCVFilter::execute,this))
                .setPolicy<core::TaskPolicy_Required>(std::list<core::BaseDataLink*>{&d_imageOut});

        p_kernel_size.addCallback([=](){ m_task.execute();});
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

    core::TaskNode::LocalTask::SPtr m_task;
};

}
