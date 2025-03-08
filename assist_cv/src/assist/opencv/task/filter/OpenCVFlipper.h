#pragma once

#include <assist/opencv/task/BaseOpenCVFilter.h>

#include <opencv2/highgui.hpp>

#include <opencv2/opencv.hpp>
#include <assist/core/ObjectFactory.h>

namespace assist::opencv::filter {

/*!
* \class OpenCVFlipper
* \brief flips image over a symetry axe
*/
class OpenCVFlipper : public BaseOpenCVFilter {
public:

    core::Params<int> p_axis;

	/*!
    * \fn OpenCVFlipper ()
	* \brief Constructor
	*/
    OpenCVFlipper()
    : p_axis(initParams(&p_axis,-1 , "axis", "axis to flip [-1 .. 1]"))	{
        p_axis.addCallback([this]() {
            if (m_localTask->isRequirementMet())
                m_localTask->execute(NULL);
        });
	}

	/*!
	* \fn void apply(const cv::Mat & imageFrom,cv::Mat & imageDest)
	* \brief apply filtering on image
	* \param[in] imageFrom : image to filter
	* \param[out] imageDest : filtered image
	*/
	void apply(const cv::Mat & imageFrom,cv::Mat & imageDest) {
        cv::flip(imageFrom, imageDest, p_axis.getValue()) ;
	}
};

}
