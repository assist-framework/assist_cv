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
* \brief Apply a same-size, single-channel mask; current implementation keeps only mask value 255.
*/
class OpenCVApplyMaskFilter : public BaseOpenCVFilter {
public:
    static const char* getDescription() {
        return "Apply a same-size single-channel 8-bit mask; only mask pixels equal to 255 currently retain the source image.";
    }



	core::DataLinkIn<OpenCVImageData> d_mask;

	/*!
	* \fn OpenCVApplyMaskFilter () 
	* \brief Constructor
	*/
	OpenCVApplyMaskFilter()
    :  d_mask(_init("mask", "Single-channel 8-bit mask matching input size; value 255 retains a pixel"))
	{
        addRequirementsConnected({&d_mask});
        addInputModification({&d_mask});
	}
    ~OpenCVApplyMaskFilter() override {
        get_modification_policy().delInput(&d_mask);
    }


	/**
	* \fn void apply(const cv::Mat & imageFrom,cv::Mat & imageDest)
	* \brief apply filtering on image
	* \param[in] imageFrom : image to filter
	* \param[out] imageDest : filtered image
	*/
	void apply(const cv::Mat & imageFrom,cv::Mat & imageDest) override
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
