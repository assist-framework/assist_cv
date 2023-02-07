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
 * \class OpenCVBoxFilter
 * \brief Class for filetering pixels in defined boxes
 */
class OpenCVBoxFilter : public BaseOpenCVFilter {
public:

	flow::DataLinkIn<std::vector<Vec4i> > d_boxes;

	/*!
	 * \fn OpenCVBoxFilter ()
	 * \brief Constructor
	 */
	OpenCVBoxFilter()
    : d_boxes(initLink(&d_boxes, "boxes", "boxes coordinates"))
	{
		d_boxes.addOption(flow::LinkOption::REQUIRED);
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
