#pragma once

#include <assist/opencv/task/BaseOpenCVFilter.h>

#include <opencv2/highgui.hpp>

#include <opencv2/opencv.hpp>
#include <opencv2/core/saturate.hpp>
#include <assist/core/ObjectFactory.h>

namespace assist::opencv::filter {

/*!
* \class OpenCVLinearTransform
* \brief out(i,j)= contrast * in(i,j) + brightness
*/
class OpenCVLinearTransform : public BaseOpenCVFilter {
public:
    static const char* getDescription() {
        return "Adjust image brightness and contrast with a linear pixel-intensity transform.";
    }


    core::Params<TrackBar1> p_contrast;
    core::Params<TrackBar1> p_brightness;

	/*!
    * \fn OpenCVLinearTransform ()
	* \brief Constructor
	*/
    OpenCVLinearTransform()
    : p_contrast(_init(TrackBar1(100,300, 100), "contrast", "Contrast percentage: 100 means unit gain in out = gain*in + brightness"))
    , p_brightness(_init(TrackBar1(0,100, 0), "brightness", "Additive pixel intensity offset (OpenCV saturates to output depth)"))	{
        addInputModification({&p_contrast,&p_brightness});
	}
    ~OpenCVLinearTransform() override {
        get_modification_policy().delInput(&p_contrast);
        get_modification_policy().delInput(&p_brightness);
    }


	/*!
	* \fn void apply(const cv::Mat & imageFrom,cv::Mat & imageDest)
	* \brief apply filtering on image
	* \param[in] imageFrom : image to filter
	* \param[out] imageDest : filtered image
	*/
    void apply(const cv::Mat & image,cv::Mat & new_image) override {
        double alpha = p_contrast.getValue()/100.0 ; int beta = p_brightness.getValue() ;
        std::cout << alpha << " " << beta << std::endl ;
        image.convertTo(new_image, -1, alpha, beta);
	}
};

}
