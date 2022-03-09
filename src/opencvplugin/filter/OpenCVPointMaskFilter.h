#pragma once

#include <opencvplugin/BaseOpenCVStreamer.h>
#include <opencvplugin/BaseOpenCVFilter.h>

#include <opencv2/highgui.hpp>

#include <opencv2/opencv.hpp>
#include <sofa/core/ObjectFactory.h>

namespace sofa {

namespace opencvplugin {

namespace filter {

/*!
* \class OpenCVPointMaskFilter
*/
class OpenCVPointMaskFilter : public BaseOpenCVFilter {
public:
	
	SOFA_CLASS (OpenCVPointMaskFilter, BaseOpenCVFilter) ;
	
	Data<TrackBar> d_dist;
	Data<TrackBar> d_decrease;
	Data<TrackBar> d_increase;
	Data<TrackBar3> d_colorInside;
	Data<TrackBar3> d_colorOutside;
    Data<std::vector<type::Vector2>> d_maskPoints;

	/*!
	* \fn OpenCVPointMaskFilter () 
	* \brief Constructor
	*/
	OpenCVPointMaskFilter()
	: d_dist(initData(&d_dist, (TrackBar)15, "dist", "distance between points"))
	, d_decrease(initData(&d_decrease,  (TrackBar)0.2, "decrease","decrease fade factor"))
	, d_increase(initData(&d_increase, (TrackBar)0.5, "increase", "increase fade factor"))
    , d_colorInside(initData(&d_colorInside, TrackBar3(type::Vector3(0,255,0)), "colorInside", "change color inside mask"))
    , d_colorOutside(initData(&d_colorOutside, TrackBar3(type::Vector3(255,255,255)), "colorOutside", "change color outsidemask"))
	, d_maskPoints(initData(&d_maskPoints, "points", "list of mask points")) {
        c_image.addCallback(std::bind(&OpenCVPointMaskFilter::update,this));
	}

	/*!
	* \fn void apply(const cv::Mat & imageFrom,cv::Mat & imageDest)
	* \brief apply filtering on image
	* \param[in] imageFrom : image to filter
	* \param[out] imageDest : filtered image
	*/
	void apply(const cv::Mat & imageFrom,cv::Mat & imageDest) {
		copyToRGB(imageFrom,imageDest);

		if (imageFrom.rows * imageFrom.cols == 0) return;

//            cvdata = cv::Mat(imageFrom.rows, imageFrom.cols, cv::DataType<double>::type);

//            for(int y=0;y<imageFrom.rows;y++) {
//                for(int x=0;x<imageFrom.cols;x++) {
//                    cvdata.at<double>(cv::Point(x,y)) = 1.0;
//                }
//            }
//        }
        const std::vector<type::Vector2> & points = d_maskPoints.getValue();

		int dist = d_dist.getValue();

		for (unsigned i=0;i<points.size();i++) {
			for (int r=-dist;r<dist;r++) {
				for (int c=-dist;c<dist;c++) {
                    if (type::Vector2(r,c).norm()>dist) continue;
					if (points[i][0]+r<0) continue;
					if (points[i][0]+r>=imageDest.rows) continue;
					if (points[i][1]+c<0) continue;
					if (points[i][1]+c>=imageDest.cols) continue;

					cv::Vec3b & pixel_mask = imageDest.at<cv::Vec3b>(cv::Point(points[i][0]+r,points[i][1]+c));

					pixel_mask = cv::Vec3b((char) d_colorInside.getValue()[0],
										(char) d_colorInside.getValue()[1],
										(char) d_colorInside.getValue()[2]);
				}
			}
		}
	}
};

}

}

}
