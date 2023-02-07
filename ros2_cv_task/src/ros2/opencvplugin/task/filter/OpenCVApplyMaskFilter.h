#pragma once

#include <ros2/opencvplugin/task/BaseOpenCVFilter.h>

#include <ros2/opencvplugin/data/OpenCVImageData.h>
#include <ros2/flow/model/TaskNode.h>
#include <ros2/flow/type/Vec.h>
#include <ros2/flow/type/RangeData.h>
#include <ros2/flow/ObjectFactory.h>
#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>

namespace ros2::opencvplugin::filter {

/*!
* \class OpenCVApplyMaskFilter
* \brief masks input color from image
*/
class OpenCVApplyMaskFilter : public BaseOpenCVFilter {
public:


	flow::DataLinkIn<OpenCVImageData> d_mask;

	/*!
	* \fn OpenCVApplyMaskFilter () 
	* \brief Constructor
	*/
	OpenCVApplyMaskFilter()
    :  d_mask( initLink(&d_mask,"mask", "masked image"))
	{
		d_mask.addOption(flow::LinkOption::REQUIRED);
	}

	/**
	* \fn void apply(const cv::Mat & imageFrom,cv::Mat & imageDest)
	* \brief apply filtering on image
	* \param[in] imageFrom : image to filter
	* \param[out] imageDest : filtered image
	*/
	void apply(const cv::Mat & imageFrom,cv::Mat & imageDest)
    {
        const cv::Mat & mask = d_mask->getValue().asCVMat();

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
