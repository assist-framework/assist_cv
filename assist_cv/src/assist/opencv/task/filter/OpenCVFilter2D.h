#pragma once

#include <assist/opencv/task/BaseOpenCVFilter.h>

#include <opencv2/highgui.hpp>

#include <opencv2/opencv.hpp>
#include <assist/core/ObjectFactory.h>

namespace assist::opencv::filter {

/*!
* \class OpenCVFilter2D
* \brief signal enhancement with convolution layer
*/
class OpenCVFilter2D : public BaseOpenCVFilter {
public:

    core::Params<int> p_kernelSize ;

    /*!
    * \fn OpenCVFilter2D ()
	* \brief Constructor
	*/
    OpenCVFilter2D()
        : p_kernelSize (initParams(&p_kernelSize, 2, "kernelsize", "size of convolution kernel"))
    {
        p_kernelSize.signal_modification.add_callback([this](core::TaskEvent_Modification*) {
            if (m_localTask->isRequirementMet())
                m_localTask->execute(NULL);
        });
    }

	/*!
	* \fn void apply(const cv::Mat & imageFrom,cv::Mat & imageDest)
    * \brief apply dft on image
	* \param[in] imageFrom : image to filter
	* \param[out] imageDest : filtered image
	*/
	void apply(const cv::Mat & imageFrom,cv::Mat & imageDest) {
        cv::Point anchor = cv::Point( -1, -1 );
        int delta = 0, ddepth = -1;
        size_t kernelSize = 2 * p_kernelSize.getValue() + 1;

        cv::Mat kernel = cv::Mat::ones(kernelSize, kernelSize, CV_32F) * -1.f/(kernelSize*kernelSize) ;
        kernel.at<float>(p_kernelSize.getValue(), p_kernelSize.getValue()) = 2.f - (1.f/kernelSize) ;

        filter2D(imageFrom, imageDest, ddepth , kernel, anchor, delta, cv::BORDER_DEFAULT );

	}
};

}
