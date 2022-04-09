#pragma once

#include <opencvplugin/BaseOpenCVStreamer.h>
#include <opencvplugin/BaseOpenCVFilter.h>

#include <opencv2/highgui.hpp>

#include <opencv2/opencv.hpp>
#include <sofa/core/ObjectFactory.h>

namespace sofa {

namespace opencvplugin {

namespace filter {

/*!
* \class OpenCVDiffFilter
* \brief Difference filtering component
*/
class OpenCVDiffFilter : public BaseOpenCVFilter {
public:

	SOFA_CLASS (OpenCVDiffFilter, BaseOpenCVFilter) ;
	Data<ImageData> d_diff;
	DataCallback c_diff;

	/*!
	* \fn OpenCVDiffFilter ()
	* \brief Constructor
	*/
	OpenCVDiffFilter()
    : d_diff(initData(&d_diff, "image2", "second image"))	{
        c_diff.addInput(&d_diff);
        c_diff.addCallback(std::bind(&OpenCVDiffFilter::update,this));
	}

	/*!
	* \fn const cv::Mat & rgbImage(const cv::Mat & img,cv::Mat & copy) 
	* \brief Tranforms grey image to rgb
	* \param[in] img : grey scale image
	* \param[out] copy : rgb image
	*/
	const cv::Mat & rgbImage(const cv::Mat & img,cv::Mat & copy) {
		if (img.channels() == 3) return img;

		copyToRGB(img,copy);
		return copy;
	}

	/*!
	* \fn void apply(const cv::Mat & imageFrom,cv::Mat & imageDest) 
	* \brief apply filtering on image
	* \param[in] imageFrom : image to filter
	* \param[out] imageDest : filtered image
	*/
	void apply(const cv::Mat & imageFrom,cv::Mat & imageDest) {
		const cv::Mat & diff = d_diff.getValue().getImage();

		if (diff.cols != imageFrom.cols || diff.rows != imageFrom.rows) {
			std::cerr << "Different size " << diff.cols << " " << imageFrom.cols << " ||| " << diff.rows << " " << imageFrom.rows << std::endl;
			return;
		}

		cv::Mat copy1;
		cv::Mat copy2;

		const cv::Mat & ref1 = rgbImage(diff,copy1);
		const cv::Mat & ref2 = rgbImage(imageFrom,copy2);

		cv::absdiff(ref1, ref2, imageDest);
	}
};

}

}

}
