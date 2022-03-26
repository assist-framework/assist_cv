#pragma once

#include <opencvplugin/BaseOpenCVStreamer.h>

#include <opencv2/highgui.hpp>

namespace sofa {

namespace opencvplugin {

namespace filter {

/*!
* \class BaseOpenCVFilter
* \brief an abstract class that should be inherited by any filter we wish to implement
*/
class BaseOpenCVFilter : public sofa::core::objectmodel::BaseObject {
public:

    SOFA_ABSTRACT_CLASS(BaseOpenCVFilter,sofa::core::objectmodel::BaseObject);

    Data<ImageData> d_imageIn;
	Data<ImageData> d_imageOut;
    DataCallback c_image;

	/*!
	* \fn BaseOpenCVFilter
	* \brief default class constructor
	*/
	BaseOpenCVFilter()
    : d_imageIn(initData(&d_imageIn, "in", "ImageFiltered",sofa::core::objectmodel::IN))
    , d_imageOut(initData(&d_imageOut, "out", "ImageFiltered",sofa::core::objectmodel::OUT)) {
        c_image.addInput(&d_imageIn);
        c_image.addCallback(std::bind(&BaseOpenCVFilter::update,this));
	}

	/*!
	* \fn virtual void update ()
	* \brief function update is called whenever filtering should be applied on the current image
	*/
	virtual void update () {
        const cv::Mat & imgFrom = d_imageIn.getValue();
        if (imgFrom.empty()) return;
        apply(imgFrom,*d_imageOut.beginEdit());
        d_imageOut.endEdit();
	}

protected:
	/*!
	* \fn virtual void apply(const cv::Mat & imageFrom,cv::Mat & imageDest)
	* \brief pure virtual method for filter application
	* \param[in] imageFrom : type cv::Mat, is the image to filter
	* \param[out] imageDest : type cv::Mat, is the filtered image
	*/
	virtual void apply(const cv::Mat & imageFrom,cv::Mat & imageDest) = 0;
};

}

}

}
