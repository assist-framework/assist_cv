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

    core::Params<TrackBar1> p_contrast;
    core::Params<TrackBar1> p_brightness;

	/*!
    * \fn OpenCVLinearTransform ()
	* \brief Constructor
	*/
    OpenCVLinearTransform()
    : p_contrast(initParams(&p_contrast,TrackBar1(100,300, 100), "contrast", "contrast"))
    , p_brightness(initParams(&p_brightness,TrackBar1(0,100, 0), "brightness", "brightness"))	{

        auto callback = [this]() {
            if (m_localTask->isRequirementMet())
                m_localTask->execute(NULL);
        };

        p_contrast.addCallback(callback);
        p_brightness.addCallback(callback);
	}

	/*!
	* \fn void apply(const cv::Mat & imageFrom,cv::Mat & imageDest)
	* \brief apply filtering on image
	* \param[in] imageFrom : image to filter
	* \param[out] imageDest : filtered image
	*/
    void apply(const cv::Mat & image,cv::Mat & new_image) {
        double alpha = p_contrast.getValue()/100.0 ; int beta = p_brightness.getValue() ;
        std::cout << alpha << " " << beta << std::endl ;
        image.convertTo(new_image, -1, alpha, beta);
	}
};

}
