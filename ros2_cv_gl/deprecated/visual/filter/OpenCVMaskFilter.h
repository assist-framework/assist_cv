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
* \class OpenCVImageMaskFilter
* \brief masks input color from image
*/
class OpenCVImageMaskFilter : public BaseOpenCVFilter {
public:
	
	SOFA_CLASS (OpenCVImageMaskFilter, BaseOpenCVFilter) ;

	Data<type::Vec4i> d_color;
	Data<type::Vec4i> d_colorReplace;

	Data<ImageData> d_mask;
	DataCallback c_mask;

	/*!
	* \fn OpenCVImageMaskFilter () 
	* \brief Constructor
	*/
	OpenCVImageMaskFilter()
	: d_color(initData(&d_color, type::Vec4i(255,255,255,255), "color", "color of the mask"))
	, d_colorReplace( initData(&d_colorReplace, type::Vec4i(0,0,0,255), "colorReplace", "color replaced"))
	, d_mask(initData(&d_mask, "mask", "masked image"))	{
        c_mask.addInput(&d_mask);
        c_mask.addCallback(std::bind(&OpenCVImageMaskFilter::update,this));
	}

	/**
	* \fn void apply(const cv::Mat & imageFrom,cv::Mat & imageDest)
	* \brief apply filtering on image
	* \param[in] imageFrom : image to filter
	* \param[out] imageDest : filtered image
	*/
	void apply(const cv::Mat & imageFrom,cv::Mat & imageDest) {
		const cv::Mat & img = d_mask.getValue().getImage();

		const cv::Vec4b black(d_colorReplace.getValue()[2],d_colorReplace.getValue()[1],d_colorReplace.getValue()[0],d_colorReplace.getValue()[3]);

		for(int y=0;y<imageFrom.rows;y++) {
			for(int x=0;x<imageFrom.cols;x++) {
				if (y>img.rows) imageDest.at<cv::Vec4b>(cv::Point(x,y)) = black;
				else if (x>img.cols) imageDest.at<cv::Vec4b>(cv::Point(x,y)) = black;
				else {
					const cv::Vec4b & pixel_mask = img.at<cv::Vec4b>(cv::Point(x,y));

					int r = pixel_mask[2]; // image loaded in bgr
					int g = pixel_mask[1];
					int b = pixel_mask[0];

					if (r != d_color.getValue()[0] || g != d_color.getValue()[1] || b != d_color.getValue()[2]) imageDest.at<cv::Vec4b>(cv::Point(x,y)) = black;
				}
			}
		}
	}
};

}

}

}
