#pragma once

#include <opencvplugin/BaseOpenCVFilter.h>
#include <sofa/core/ObjectFactory.h>

#include <opencv2/highgui.hpp>

#include <opencv2/opencv.hpp>

namespace sofa {

namespace opencvplugin {

namespace filter {

// note : check filter's usability
/*!
* \class OpenCVUpdateFilter
* \brief No filter applied here
*/
class OpenCVUpdateFilter : public BaseOpenCVFilter {
public:
	SOFA_CLASS (OpenCVUpdateFilter, BaseOpenCVFilter) ;
	
	Data<bool> d_update;

	OpenCVUpdateFilter()
    : d_update(initData(&d_update,true , "update", "")) {
    }

    /*!
    * \fn void update ()
    * \brief update does nothing here so we can freeze the animation
    */
    void update () override {
        if (! d_update.getValue()) return;
        BaseOpenCVFilter::update();
    }

    /*!
	* fn void apply(const cv::Mat & imageFrom,cv::Mat & imageDest)
	* \brief 'apply' method implementation of virtual 'apply' method in BaseOpenCVFilter
	* \param[in] imageFrom : type cv::Mat, is the image to filter
	* \param[out] imageDest : type cv::Mat, is the filtered image
	*/
    void apply(const cv::Mat & /*imageFrom*/,cv::Mat & /*imageDest*/) override {}

};

}

}

}
