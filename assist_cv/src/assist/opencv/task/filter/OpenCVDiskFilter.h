#pragma once

#include <assist/opencv/task/BaseOpenCVFilter.h>

#include <opencv2/highgui.hpp>

#include <opencv2/opencv.hpp>
#include <assist/core/ObjectFactory.h>

namespace assist::opencv::filter {

/*!
 * \class OpenCVDiskFilter
 * \brief Keep pixels within any configured circular region; clear all other pixels.
 */
class OpenCVDiskFilter : public BaseOpenCVFilter {
public:
    static const char* getDescription() {
        return "Keep pixels inside one or more circular regions of a shared radius; clear the rest.";
    }

	
    core::Params<std::vector<Vec2i> > p_diskCenters;
    core::Params<double > p_diskRadius;

	/*!
	 * \fn OpenCVDiskFilter ()
	 * \brief Constructor
	 */
	OpenCVDiskFilter()
    : p_diskCenters(_init("diskCenters", "Centers of circular regions as pixel coordinates (x,y)"))
    , p_diskRadius(_init(0.0,"diskRadius", "Radius in pixels shared by every disk center (must be nonnegative)"))
    {
        addInputModification({&p_diskCenters,&p_diskRadius});
	}
    ~OpenCVDiskFilter() override {
        get_modification_policy().delInput(&p_diskCenters);
        get_modification_policy().delInput(&p_diskRadius);
    }


	/*!
	 * \fn void apply(const cv::Mat & imageFrom,cv::Mat & imageDest
	 * \brief apply filtering on image
	 * \param[in] imageFrom : image to filter
	 * \param[out] imageDest : filtered image
	 */
	void apply(const cv::Mat & imageFrom,cv::Mat & imageDest) override {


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
