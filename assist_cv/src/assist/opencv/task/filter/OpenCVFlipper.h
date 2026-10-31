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
    static const char* getDescription() {
        return "Flip an image vertically, horizontally or along both axes.";
    }


    core::Params<int> p_axis;

	/*!
    * \fn OpenCVFlipper ()
	* \brief Constructor
	*/
    OpenCVFlipper()
    : p_axis(_init(-1 , "axis", "Flip axis: 0=vertical, 1=horizontal, -1=both axes"))	{
        addInputModification({&p_axis});
	}
    ~OpenCVFlipper() override {
        get_modification_policy().delInput(&p_axis);
    }


	/*!
	* \fn void apply(const cv::Mat & imageFrom,cv::Mat & imageDest)
	* \brief apply filtering on image
	* \param[in] imageFrom : image to filter
	* \param[out] imageDest : filtered image
	*/
	void apply(const cv::Mat & imageFrom,cv::Mat & imageDest) override {
        cv::flip(imageFrom, imageDest, p_axis.getValue()) ;
	}
};

}
