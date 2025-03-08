#pragma once

#include <assist/opencv/task/BaseOpenCVFilter.h>

#include <opencv2/highgui.hpp>

#include <opencv2/opencv.hpp>
#include <assist/core/ObjectFactory.h>

namespace assist::opencv::filter {

/*!
 * \class OpenCVDiskFilter
 * \brief Class for filetering pixels in defined boxes
 */
class OpenCVDiskFilter : public BaseOpenCVFilter {
public:
	
    core::Params<std::vector<Vec2i> > p_diskCenters;
    core::Params<double > p_diskRadius;

	/*!
	 * \fn OpenCVDiskFilter ()
	 * \brief Constructor
	 */
	OpenCVDiskFilter()
    : p_diskCenters(initParams(&p_diskCenters, "diskCenters", "disk coordinates"))
    , p_diskRadius(initParams(&p_diskRadius, 0.0,"diskRadius", "disk radius, the first one is used for every disk if #radius != #coordinates"))
    {
        p_diskCenters.addCallback([this]() {
            if (m_localTask->isRequirementMet())
                m_localTask->execute(NULL);
        });
        p_diskRadius.addCallback([this]() {
            if (m_localTask->isRequirementMet())
                m_localTask->execute(NULL);
        });
	}

	/*!
	 * \fn void apply(const cv::Mat & imageFrom,cv::Mat & imageDest
	 * \brief apply filtering on image
	 * \param[in] imageFrom : image to filter
	 * \param[out] imageDest : filtered image
	 */
	void apply(const cv::Mat & imageFrom,cv::Mat & imageDest) {


		imageFrom.copyTo(imageDest);
		for(int y=0;y<imageFrom.rows;y++)
        {
			for(int x=0;x<imageFrom.cols;x++)
            {
                bool pointIsInBox = false;

                for (unsigned i = 0; i<p_diskCenters.getValue().size(); i++)
                {

                    pointIsInBox |= inDisk(Vec2i(x,y),p_diskCenters.getValue()[i],p_diskRadius.getValue());
				}
                if (!pointIsInBox)
                {
                    imageDest.col(x).row(y) *= 0;
                }
            }
		}
	}


    static bool inDisk(Vec2i p , Vec2i disk, double r)
    {
        Vec2i V = (disk-p);
        return (sqrt(pow(V[0],2.0) + pow(V[1],2.0)  ) <= r);
    }
};

}
