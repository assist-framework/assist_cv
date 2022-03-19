#pragma once

#include <opencvplugin/BaseOpenCVFilter.h>

#include <opencv2/highgui.hpp>

#include <opencv2/opencv.hpp>
#include <opencv2/core/saturate.hpp>
#include <sofa/core/ObjectFactory.h>

namespace sofa {

namespace opencvplugin {

namespace filter {

/*!
* \class OpenCVLinearTransform
* \brief out(i,j)= contrast * in(i,j) + brightness
*/
class OpenCVLinearTransform : public BaseOpenCVFilter {
public:
    SOFA_CLASS(OpenCVLinearTransform,BaseOpenCVFilter);

    Data<TrackBar1> d_contrast;
    Data<TrackBar1> d_brightness;
    core::objectmodel::DataCallback c_contrast_brightness;

	/*!
    * \fn OpenCVLinearTransform ()
	* \brief Constructor
	*/
    OpenCVLinearTransform()
        : d_contrast(initData(&d_contrast,TrackBar1(100,300, 100), "contrast", "contrast"))
        , d_brightness(initData(&d_brightness,TrackBar1(0,100, 0), "brightness", "brightness"))	{
        c_contrast_brightness.addInputs({&d_contrast, &d_brightness});
        c_contrast_brightness.addCallback(std::bind(&OpenCVLinearTransform::update,this));
	}

	/*!
	* \fn void apply(const cv::Mat & imageFrom,cv::Mat & imageDest)
	* \brief apply filtering on image
	* \param[in] imageFrom : image to filter
	* \param[out] imageDest : filtered image
	*/
    void apply(const cv::Mat & image,cv::Mat & new_image) {
        double alpha = d_contrast.getValue()/100.0 ; int beta = d_brightness.getValue() ;
        std::cout << alpha << " " << beta << std::endl ;
        image.convertTo(new_image, -1, alpha, beta);
	}
};

}

}

}
