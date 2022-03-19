#pragma once

#include <opencvplugin/BaseOpenCVTracker.h>

#include <opencv2/highgui.hpp>

#include <opencv2/opencv.hpp>
#include <opencv2/highgui/highgui.hpp>
#include <opencv2/imgproc/imgproc.hpp>
#include <sofa/core/ObjectFactory.h>

#if CV_MAJOR_VERSION >= 3
namespace cv
{
template<typename T> using vector=std::vector<T>;
}
#endif

namespace sofa {

namespace opencvplugin {

namespace tracker {

/*!
 * \class OpenCVHoughCircleTracker
 * \brief Tracks Hough circles in a transformed image
 */
class OpenCVHoughCircleTracker : public BaseOpenCVTracker {
public:

	SOFA_CLASS (OpenCVHoughCircleTracker, BaseOpenCVTracker) ;
	
	Data<double> f_distpoint;
	Data<double> f_cany;
	Data<double> f_center;
	Data<double> f_minradius;
	Data<double> f_maxradius;
	
	Data<ImageData> d_image ;
    Data<ImageData> d_imageout;

	DataCallback c_callback ;
	
	OpenCVHoughCircleTracker()
        : f_distpoint(initData(&f_distpoint, (double) 1.0, "distpoint", "Minimum distance between detected centers"))
        , f_cany(initData(&f_cany, 200.0, "cany", "Upper threshold for the internal Canny edge detector"))
        , f_center(initData(&f_center, 100.0, "center", "Threshold for center detection."))
        , f_minradius(initData(&f_minradius, 1.0, "minradius", "Minimum radio to be detected. If unknown, put 1.0 as default."))
        , f_maxradius(initData(&f_maxradius, 10.0, "maxradius", "Maximum radius to be detected. If unknown, put 10.0 as default"))
        , d_image (initData(&d_image, "image", "image on which circles shoud be tracked"))
        , d_imageout (initData(&d_imageout, "circimg", "image with hough circles on it"))
    {
        c_callback.addInputs({&f_distpoint,&f_cany,&f_center,&f_minradius,&f_maxradius,&d_image});
        c_callback.addCallback(std::bind(&OpenCVHoughCircleTracker::update,this));
//        d_image.getValue().addDebugTrackbar(f_distpoint,255,1);
//        d_image.getValue().addDebugTrackbar(f_cany,255,1);
//        d_image.getValue().addDebugTrackbar(f_center,255,1);
//        d_image.getValue().addDebugTrackbar(f_minradius,255,1);
//        d_image.getValue().addDebugTrackbar(f_maxradius,255,1);
	}

	void update () {
		
		const cv::Mat & imageFrom = d_image.getValue().getImage() ; 
		std::vector<type::Vector2> & out = *d_out.beginEdit();
		
		track(imageFrom, out);
		
		d_out.endEdit();
	}
	
	void track(const cv::Mat & imageFrom, std::vector<type::Vector2> & out) {
		// find the contours in both the loaded image and the canny filtered image
		cv::Mat imageDest;
		copyToGray(imageFrom,imageDest);
		cv::vector<cv::Vec3f> circles;
		/// Apply the Hough Transform to find the circles
        cv::HoughCircles(
            imageDest, circles,
            cv::HOUGH_GRADIENT, 2,
            f_distpoint.getValue(),
            f_cany.getValue(),
            f_center.getValue(),
            f_minradius.getValue(),
            f_maxradius.getValue()
        );

		for( size_t i = 0; i < circles.size(); i++ ) {
			out.push_back(type::Vector2(circles[i][0], circles[i][1]));
		}

        // draw houghcircles
        cv::Mat src = imageDest.clone() ;
        for( size_t i = 0; i < circles.size(); i++ ) {
            cv::Vec3i c = circles[i];
            cv::Point center = cv::Point(c[0], c[1]);
            // circle center
            cv::circle( src, center, 1, cv::Scalar(0,100,100), 3, cv::LINE_AA);
            // circle outline
            int radius = c[2];
            cv::circle( src, center, radius, cv::Scalar(255,0,255), 3, cv::LINE_AA);
        }
        d_imageout.setValue (ImageData(src)) ;
	}

};


}

}

}
