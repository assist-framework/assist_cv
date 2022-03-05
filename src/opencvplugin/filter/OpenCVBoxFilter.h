#pragma once

#include <opencvplugin/BaseOpenCVFilter.h>

#include <opencv2/highgui.hpp>

#include <opencv2/opencv.hpp>
#include <sofa/core/ObjectFactory.h>

namespace sofa {

namespace opencvplugin {

namespace filter {

/*!
 * \class OpenCVBoxFilter
 * \brief Class for filetering pixels in defined boxes
 */
class OpenCVBoxFilter : public BaseOpenCVFilter {

public:
	
	SOFA_CLASS (OpenCVBoxFilter, BaseOpenCVFilter) ;
	
	Data<sofa::type::vector<type::Vec4i> > d_boxes;
	DataCallback c_boxes;

	/*!
	 * \fn OpenCVBoxFilter ()
	 * \brief Constructor
	 */
	OpenCVBoxFilter()
    : d_boxes(initData(&d_boxes, "boxes", "boxes coordinates")) {
        c_boxes.addInput(&d_boxes);
        c_boxes.addCallback(std::bind(&OpenCVBoxFilter::update,this));
	}

	/*!
	 * \fn void apply(const cv::Mat & imageFrom,cv::Mat & imageDest
	 * \brief apply filtering on image
	 * \param[in] imageFrom : image to filter
	 * \param[out] imageDest : filtered image
	 */
	void apply(const cv::Mat & imageFrom,cv::Mat & imageDest) {
		const cv::Vec4b black(0,0,0,255);

		imageFrom.copyTo(imageDest);
		for(int y=0;y<imageFrom.rows;y++) {
			for(int x=0;x<imageFrom.cols;x++) {
				for (unsigned b=0;b<d_boxes.getValue().size();b++) {
					if (x<d_boxes.getValue()[b][0] || x>d_boxes.getValue()[b][1] || y<d_boxes.getValue()[b][2] || y>d_boxes.getValue()[b][3]) imageDest.at<cv::Vec4b>(cv::Point(x,y)) = black;
				}
			}
		}
	}
};

}

}

}
