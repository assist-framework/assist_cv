#pragma once

#include <opencvplugin/BaseOpenCVFilter.h>

#include <opencv2/highgui.hpp>

#include <opencv2/opencv.hpp>
#include <ros2/flow/ObjectFactory.h>

namespace ros2::opencvplugin::filter {

/*!
 * \class OpenCVDiskFilter
 * \brief Class for filetering pixels in defined boxes
 */
class OpenCVDiskFilter : public BaseOpenCVFilter {
public:
	
    Data<std::vector<Vec2i> > d_diskCenters;
    Data<double > d_diskRadius;
	DataCallback c_update;

	/*!
	 * \fn OpenCVDiskFilter ()
	 * \brief Constructor
	 */
	OpenCVDiskFilter()
    : d_diskCenters(initData(&d_diskCenters, "diskCenters", "disk coordinates"))
    , d_diskRadius(initData(&d_diskRadius, 0.0,"diskRadius", "disk radius, the first one is used for every disk if #radius != #coordinates"))
    {
        c_update.addInputs({&d_diskCenters,&d_diskRadius});
        c_update.addCallback(std::bind(&OpenCVDiskFilter::update,this));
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

				for (unsigned i = 0; i<d_diskCenters.getValue().size(); i++)
                {

                    pointIsInBox |= inDisk(Vec2i(x,y),d_diskCenters.getValue()[i],d_diskRadius.getValue());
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
