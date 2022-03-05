#pragma once

#include <opencvplugin/BaseOpenCVFilter.h>

#include <opencv2/highgui.hpp>

#include <opencv2/opencv.hpp>
#include <sofa/core/ObjectFactory.h>

namespace sofa {

namespace opencvplugin {

namespace filter {

/*!
* \class OpenCVFlipper
* \brief flips image over a symetry axe
*/
class OpenCVFlipper : public BaseOpenCVFilter {
public:
    SOFA_CLASS(OpenCVFlipper,BaseOpenCVFilter);

    Data<int> d_axis;
    core::objectmodel::DataCallback c_axis;

	/*!
    * \fn OpenCVFlipper ()
	* \brief Constructor
	*/
    OpenCVFlipper()
    : d_axis(initData(&d_axis,-1 , "axis", "axis to flip [-1 .. 1]"))	{
        c_axis.addInput(&d_axis);
        c_axis.addCallback(std::bind(&OpenCVFlipper::update,this));
	}

	/*!
	* \fn void apply(const cv::Mat & imageFrom,cv::Mat & imageDest)
	* \brief apply filtering on image
	* \param[in] imageFrom : image to filter
	* \param[out] imageDest : filtered image
	*/
	void apply(const cv::Mat & imageFrom,cv::Mat & imageDest) {
        cv::flip(imageFrom, imageDest, d_axis.getValue()) ;
	}
};

}

}

}
