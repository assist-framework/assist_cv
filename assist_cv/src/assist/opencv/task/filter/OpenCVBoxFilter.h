#pragma once


#include <assist/opencv/task/BaseOpenCVFilter.h>

#include <assist/opencv/data/OpenCVImageData.h>
#include <assist/core/model/TaskNode.h>
#include <assist/core/type/Vec.h>
#include <assist/core/type/RangeData.h>
#include <assist/core/ObjectFactory.h>
#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>

namespace assist::opencv {

/*!
 * \class OpenCVBoxFilter
 * \brief Class for filetering pixels in defined boxes
 */
class OpenCVBoxFilter : public BaseOpenCVFilter {
public:

	core::DataLinkIn<std::vector<Vec4i> > d_boxes;

	/*!
	 * \fn OpenCVBoxFilter ()
	 * \brief Constructor
	 */
	OpenCVBoxFilter()
    : d_boxes(initLink(&d_boxes, "boxes", "boxes coordinates"))
	{
        core::LocalTask::TaskConstructor t(m_localTask);
        t.addRequirements<core::TaskRequirement_Connected>({&d_boxes})
         .addInputs<core::TaskInput_OnEvent<core::TaskEvent_Modification> >({&d_boxes});
	}

	/*!
	 * \fn void apply(const cv::Mat & imageFrom,cv::Mat & imageDest
	 * \brief apply filtering on image
	 * \param[in] imageFrom : image to filter
	 * \param[out] imageDest : filtered image
	 */
	void apply(const cv::Mat & imageFrom,cv::Mat & imageDest) {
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
