#pragma once

#include <opencvplugin/BaseOpenCVFilter.h>

#include <opencv2/highgui.hpp>

#include <opencv2/opencv.hpp>
#include <ros2/flow/ObjectFactory.h>

namespace ros2::opencvplugin::filter {

/*!
 * \class OpenCVBoxFilter
 * \brief Class for filetering pixels in defined boxes
 */
class OpenCVBoxFilter : public BaseOpenCVFilter {
public:
	
    Data<std::vector<Vec4i> > d_boxes;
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
        int nbChannels = imageFrom.channels();

		imageFrom.copyTo(imageDest);
		for(int y=0;y<imageFrom.rows;y++)
        {
			for(int x=0;x<imageFrom.cols;x++)
            {
                bool pointIsInBox = false;
				for (auto box : d_boxes.getValue()) {
                    pointIsInBox |= inBox(Vec2i(x,y),box);
				}
                if (!pointIsInBox)
                {
                    imageDest.col(x).row(y) *= 0;
                }
            }
		}
	}


    static bool inBox(Vec2i p , Vec4i box)
    {
        return ((p[0]>=box[0]) && (p[0]<=box[1]) && (p[1]>=box[2]) && (p[1]<=box[3]) );
    }
};

}
