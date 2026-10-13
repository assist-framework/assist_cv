#pragma once

#include <assist/opencv/task/BaseOpenCVStreamer.h>
#include <assist/opencv/task/BaseOpenCVFilter.h>

#include <opencv2/highgui.hpp>

#include <opencv2/opencv.hpp>
#include <assist/core/ObjectFactory.h>

namespace assist::opencv::filter {

/*!
* \class OpenCVPointMaskFilter
* \brief Paint circular regions around configured points; pixels outside remain unchanged.
*/
class OpenCVPointMaskFilter : public BaseOpenCVFilter {
public:
    static const char* getDescription() {
        return "Paint solid circular regions centered on a list of image points.";
    }

	
    core::Params<TrackBar> p_dist;
    core::Params<TrackBar> p_decrease;
    core::Params<TrackBar> p_increase;
    core::Params<TrackBar3> p_colorInside;
    core::Params<TrackBar3> p_colorOutside;
    core::Params<std::vector<Vec2d>> p_maskPoints;

	/*!
	* \fn OpenCVPointMaskFilter () 
	* \brief Constructor
	*/
	OpenCVPointMaskFilter()
    : p_dist(_init((TrackBar)15, "dist", "Brush radius in pixels around each point"))
    , p_decrease(_init((TrackBar)0.2, "decrease","Legacy fade parameter; not currently used by apply()"))
    , p_increase(_init((TrackBar)0.5, "increase", "Legacy fade parameter; not currently used by apply()"))
    , p_colorInside(_init(TrackBar3(Vector3(0,255,0)), "colorInside", "Pixel color inside each painted disk (OpenCV channel order)"))
    , p_colorOutside(_init(TrackBar3(Vector3(255,255,255)), "colorOutside", "Legacy outside color; not currently used by apply()"))
    , p_maskPoints(_init("points", "Center points for painted circular regions (pixel coordinates)")) {}

	/*!
	* \fn void apply(const cv::Mat & imageFrom,cv::Mat & imageDest)
	* \brief apply filtering on image
	* \param[in] imageFrom : image to filter
	* \param[out] imageDest : filtered image
	*/
	void apply(const cv::Mat & imageFrom,cv::Mat & imageDest) override {
		copyToRGB(imageFrom,imageDest);

		if (imageFrom.rows * imageFrom.cols == 0) return;

//            cvdata = cv::Mat(imageFrom.rows, imageFrom.cols, cv::DataType<double>::type);

//            for(int y=0;y<imageFrom.rows;y++) {
//                for(int x=0;x<imageFrom.cols;x++) {
//                    cvdata.at<double>(cv::Point(x,y)) = 1.0;
//                }
//            }
//        }
        const std::vector<Vec2d> & points = p_maskPoints.getValue();

        int dist = p_dist.getValue();

		for (unsigned i=0;i<points.size();i++) {
			for (int r=-dist;r<dist;r++) {
				for (int c=-dist;c<dist;c++) {
                    if (Vec2d(r,c).norm()>dist) continue;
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
