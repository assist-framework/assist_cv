#pragma once

#include <assist/opencv/task/BaseOpenCVFilter.h>

#include <opencv2/highgui.hpp>

#include <opencv2/opencv.hpp>
#include <assist/core/ObjectFactory.h>

namespace assist::opencv::filter {

/*!
* \class OpenCVCannyFilter
* \brief Canny edge detection component
*/
class OpenCVCannyFilter : public BaseOpenCVFilter {
public:

    core::Params<TrackBar2> d_cannyRangeThreshold;

	/*!
	* \fn OpenCVCannyFilter ()
	* \brief Constructor
	*/
	OpenCVCannyFilter()
    : d_cannyRangeThreshold(initParams(&d_cannyRangeThreshold,TrackBar2(Vector2(80,250)), "range", "range of canny filter"))	{
        auto callback = [this]() {
            if (m_localTask->isRequirementMet())
                m_localTask->execute(NULL);
        };

        d_cannyRangeThreshold.addCallback(callback);

	}

	/*!
	* \fn void apply(const cv::Mat & imageFrom,cv::Mat & imageDest)
	* \brief apply filtering on image
	* \param[in] imageFrom : image to filter
	* \param[out] imageDest : filtered image
	*/
	void apply(const cv::Mat & imageFrom,cv::Mat & imageDest) {
		copyToGray(imageFrom,imageDest);
		cv::Canny( imageDest, imageDest, d_cannyRangeThreshold.getValue()[0], d_cannyRangeThreshold.getValue()[1]);
	}
};

}
