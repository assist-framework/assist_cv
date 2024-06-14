#pragma once

#include <assist/opencv/task/BaseOpenCVStreamer.h>
#include <assist/opencv/task/BaseOpenCVFilter.h>

#include <opencv2/highgui.hpp>

#include <opencv2/opencv.hpp>
#include <assist/core/ObjectFactory.h>

namespace assist::opencv::filter {

/*!
* \class OpenCVPointMaskFilter
*/
class OpenCVPointMaskFilter : public BaseOpenCVFilter {
public:
	
    core::Params<TrackBar> p_dist;
    core::Params<TrackBar> p_decrease;
    core::Params<TrackBar> p_increase;
    core::Params<TrackBar3> p_colorInside;
    core::Params<TrackBar3> p_colorOutside;
    core::Params<std::vector<Vector2>> p_maskPoints;

	/*!
	* \fn OpenCVPointMaskFilter () 
	* \brief Constructor
	*/
	OpenCVPointMaskFilter()
    : p_dist(initParams(&p_dist, (TrackBar)15, "dist", "distance between points"))
    , p_decrease(initParams(&p_decrease,  (TrackBar)0.2, "decrease","decrease fade factor"))
    , p_increase(initParams(&p_increase, (TrackBar)0.5, "increase", "increase fade factor"))
    , p_colorInside(initParams(&p_colorInside, TrackBar3(Vector3(0,255,0)), "colorInside", "change color inside mask"))
    , p_colorOutside(initParams(&p_colorOutside, TrackBar3(Vector3(255,255,255)), "colorOutside", "change color outsidemask"))
    , p_maskPoints(initParams(&p_maskPoints, "points", "list of mask points")) {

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
        const std::vector<Vector2> & points = p_maskPoints.getValue();

        int dist = p_dist.getValue();

		for (unsigned i=0;i<points.size();i++) {
			for (int r=-dist;r<dist;r++) {
				for (int c=-dist;c<dist;c++) {
                    if (Vector2(r,c).norm()>dist) continue;
					if (points[i][0]+r<0) continue;
					if (points[i][0]+r>=imageDest.rows) continue;
					if (points[i][1]+c<0) continue;
					if (points[i][1]+c>=imageDest.cols) continue;

					cv::Vec3b & pixel_mask = imageDest.at<cv::Vec3b>(cv::Point(points[i][0]+r,points[i][1]+c));

                    pixel_mask = cv::Vec3b((char) p_colorInside.getValue()[0],
                                        (char) p_colorInside.getValue()[1],
                                        (char) p_colorInside.getValue()[2]);
				}
			}
		}
	}
};

}
