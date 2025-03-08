#pragma once

#include <assist/opencv/task/BaseOpenCVStreamer.h>
#include <assist/opencv/task/BaseOpenCVFilter.h>

#include <opencv2/highgui.hpp>

#include <opencv2/opencv.hpp>
#include <assist/core/ObjectFactory.h>

namespace assist::opencv::filter {

/*!
* \class OpenCVImageMaskFilter
* \brief masks input color from image
*/
class OpenCVImageMaskFilter : public BaseOpenCVFilter {
public:
	
    core::Params<Vec4i> p_color;
    core::Params<Vec4i> p_colorReplace;

    core::DataLinkIn<OpenCVImageData> d_mask;

	/*!
	* \fn OpenCVImageMaskFilter () 
	* \brief Constructor
	*/
	OpenCVImageMaskFilter()
    : p_color(initParams(&p_color, Vec4i(255,255,255,255), "color", "color of the mask"))
    , p_colorReplace( initParams(&p_colorReplace, Vec4i(0,0,0,255), "colorReplace", "color replaced"))
    , d_mask(initLink(&d_mask,"mask", "masked image"))	{
        core::LocalTask::TaskConstructor(m_localTask)
        .addRequirements(core::TaskRequirement_Connected::create({&d_mask}))
        .addInputs(core::TaskInput_OnModification::create({&d_mask}))
        ;

        auto callback = [this]() {
            if (m_localTask->isRequirementMet())
                m_localTask->execute(NULL);
        };

        p_color.addCallback(callback);
        p_colorReplace.addCallback(callback);
    }

	/**
	* \fn void apply(const cv::Mat & imageFrom,cv::Mat & imageDest)
	* \brief apply filtering on image
	* \param[in] imageFrom : image to filter
	* \param[out] imageDest : filtered image
	*/
	void apply(const cv::Mat & imageFrom,cv::Mat & imageDest) {
        const cv::Mat & img = d_mask.getValue().asCVMat();

        const cv::Vec4b black(p_colorReplace.getValue()[2],p_colorReplace.getValue()[1],p_colorReplace.getValue()[0],p_colorReplace.getValue()[3]);

		for(int y=0;y<imageFrom.rows;y++) {
			for(int x=0;x<imageFrom.cols;x++) {
				if (y>img.rows) imageDest.at<cv::Vec4b>(cv::Point(x,y)) = black;
				else if (x>img.cols) imageDest.at<cv::Vec4b>(cv::Point(x,y)) = black;
				else {
					const cv::Vec4b & pixel_mask = img.at<cv::Vec4b>(cv::Point(x,y));

					int r = pixel_mask[2]; // image loaded in bgr
					int g = pixel_mask[1];
					int b = pixel_mask[0];

                    if (r != p_color.getValue()[0] || g != p_color.getValue()[1] || b != p_color.getValue()[2]) imageDest.at<cv::Vec4b>(cv::Point(x,y)) = black;
				}
			}
		}
	}
};

}
