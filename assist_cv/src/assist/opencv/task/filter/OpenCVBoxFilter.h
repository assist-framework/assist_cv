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
 * \class OpenCVBoxFilter
 * \brief Class for filetering pixels in defined boxes
 */
class OpenCVBoxFilter : public BaseOpenCVFilter {
public:
    static const char* getDescription() {
        return "Keep image pixels inside the specified rectangular regions; clear pixels outside the boxes.";
    }


    core::Params<std::vector<Vec4i> > d_boxes;

	/*!
	 * \fn OpenCVBoxFilter ()
	 * \brief Constructor
	 */
	OpenCVBoxFilter()
    : d_boxes(_init("boxes", "Rectangular regions in image pixel coordinates"))
	{
        addInputModification({&d_boxes});
	}
    ~OpenCVBoxFilter() override {
        get_modification_policy().delInput(&d_boxes);
    }


	/*!
	 * \fn void apply(const cv::Mat & imageFrom,cv::Mat & imageDest
	 * \brief apply filtering on image
	 * \param[in] imageFrom : image to filter
	 * \param[out] imageDest : filtered image
	 */
	void apply(const cv::Mat & imageFrom,cv::Mat & imageDest) override {
//        int nbChannels = imageFrom.channels();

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
