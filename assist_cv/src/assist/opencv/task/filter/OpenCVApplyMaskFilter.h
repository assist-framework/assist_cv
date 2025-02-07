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
* \class OpenCVApplyMaskFilter
* \brief masks input color from image
*/
class OpenCVApplyMaskFilter : public BaseOpenCVFilter {
public:


	core::DataLinkIn<OpenCVImageData> d_mask;

	/*!
	* \fn OpenCVApplyMaskFilter () 
	* \brief Constructor
	*/
	OpenCVApplyMaskFilter()
    :  d_mask( initLink(&d_mask,"mask", "masked image"))
	{
        core::LocalTask::TaskConstructor(m_localTask)
        .addRequirements(core::TaskRequirement_Connected::create({&d_mask}))
        .addInputs(core::TaskInput_OnModification::create({&d_mask}));
	}

	/**
	* \fn void apply(const cv::Mat & imageFrom,cv::Mat & imageDest)
	* \brief apply filtering on image
	* \param[in] imageFrom : image to filter
	* \param[out] imageDest : filtered image
	*/
	void apply(const cv::Mat & imageFrom,cv::Mat & imageDest)
    {
        const cv::Mat & mask = d_mask.getValue().asCVMat();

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
