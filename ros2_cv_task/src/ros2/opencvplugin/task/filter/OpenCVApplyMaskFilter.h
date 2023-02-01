#pragma once

#include <opencvplugin/BaseOpenCVStreamer.h>
#include <opencvplugin/BaseOpenCVFilter.h>

#include <opencv2/highgui.hpp>

#include <opencv2/opencv.hpp>
#include <ros2/flow/ObjectFactory.h>

namespace ros2::opencvplugin::filter {

/*!
* \class OpenCVApplyMaskFilter
* \brief masks input color from image
*/
class OpenCVApplyMaskFilter : public BaseOpenCVFilter {
public:


    image::DataImage d_mask;
	DataCallback c_mask;

	/*!
	* \fn OpenCVApplyMaskFilter () 
	* \brief Constructor
	*/
	OpenCVApplyMaskFilter()
    :  d_mask("mask", "masked image",this)	{
        c_mask.addInput(&d_mask);
        c_mask.addCallback(std::bind(&OpenCVApplyMaskFilter::update,this));
	}

	/**
	* \fn void apply(const cv::Mat & imageFrom,cv::Mat & imageDest)
	* \brief apply filtering on image
	* \param[in] imageFrom : image to filter
	* \param[out] imageDest : filtered image
	*/
	void apply(const cv::Mat & imageFrom,cv::Mat & imageDest)
    {
        const cv::Mat & mask = d_mask.getValue<cv::Mat>();

        if((mask.rows != imageFrom.rows) || (mask.cols != imageFrom.cols))
            return;
        if((mask.channels()!=1))
        {
            std::cout<<"OpenCVApplyMaskFilter : MASK IMAGE SHOULD ONLY HAVE ONE CHANNEL" << std::endl;
            return;
        }
        imageFrom.copyTo(imageDest);

		for(int y=0;y<imageFrom.rows;y++) {
			for(int x=0;x<imageFrom.cols;x++) {
				imageDest.col(x).row(y) *= mask.at<uchar>(y,x)/255;
			}
		}
	}
};

}
