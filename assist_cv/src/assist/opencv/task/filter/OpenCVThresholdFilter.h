#pragma once


#include <assist/opencv/task/BaseOpenCVFilter.h>

#include <assist/opencv/data/OpenCVImageData.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/type/Vec.h>
#include <assist/core/type/RangeData.h>
#include <assist/core/ObjectFactory.h>
#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>

namespace assist::opencv::filter {

/*!
* \class OpenCVThresholdFilter
* \brief Convert to grayscale, then apply the selected OpenCV threshold mode.
*/
class OpenCVThresholdFilter : public BaseOpenCVFilter {
public:
    static const char* getDescription() {
        return "Convert an image to grayscale and apply the selected OpenCV intensity threshold mode.";
    }


	core::Params<TrackBar> p_threshold_value;
	core::Params<TrackBar> p_threshold_type;

	/*!
	* \fn OpenCVThresholdFilter () 
	* \brief Constructor
	*/
	OpenCVThresholdFilter()
    : p_threshold_value(_init(TrackBar(0), "value", "Grayscale threshold intensity (typically 0..255 for 8-bit images)"))
    , p_threshold_type(_init(TrackBar(3,4), "threshold_type", "OpenCV mode: 0=binary, 1=inverted binary, 2=truncation, 3=to-zero, 4=inverted to-zero"))
    {
        addInputModification({&p_threshold_value,&p_threshold_type});
	}
    ~OpenCVThresholdFilter() override {
        get_modification_policy().delInput(&p_threshold_value);
        get_modification_policy().delInput(&p_threshold_type);
    }


	/*!
	* \fn void apply(const cv::Mat & imageFrom,cv::Mat & imageDest)
	* \brief apply filtering on image
	* \param[in] imageFrom : image to filter
	* \param[out] imageDest : filtered image
	*/
	void apply(const cv::Mat & imageFrom,cv::Mat & imageDest) override {
		copyToGray(imageFrom, imageDest);

		int const max_BINARY_value = 255;

        cv::threshold( imageDest, imageDest, p_threshold_value.getValue(), max_BINARY_value,p_threshold_type.getValue() );
	}

};

}
