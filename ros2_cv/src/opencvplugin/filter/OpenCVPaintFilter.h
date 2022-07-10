#pragma once

#include <opencvplugin/BaseOpenCVFilter.h>
#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>
#include <ros2/flow/ObjectFactory.h>

namespace ros2::opencvplugin::filter {

class OpenCVPaintFilter : public BaseOpenCVFilter {
public:
	
	Data<TrackBar3> d_color;
	Data<TrackBar> d_radius;
    Data<image::ImageData> d_mask;
	DataCallback c_mask;

	/**
	* @brief Constructor
	*/
	OpenCVPaintFilter()
    : d_color(initData(&d_color, TrackBar3(Vector3(0,255,0)), "color", "masked color"))
	, d_radius(initData(&d_radius, TrackBar(6), "radius", "radius "))
    , d_mask(initData(&d_mask, "mask", "masked image")){
		m_state = 0;

        c_mask.addInput(&d_mask);
        c_mask.addCallback(std::bind(&OpenCVPaintFilter::update,this));
	}

	/**
	* @brief apply filtering on image
	* @param[in] imageFrom : image to filter
	* @param[out] imageDest : filtered image
	*/
	void apply(const cv::Mat & imageFrom,cv::Mat & imageDest) {
		copyToRGB(imageFrom,imageDest);
        const cv::Mat & mask = d_mask.getValue().cget<cv::Mat>();

		if (mask.empty()) {
             d_mask.beginEdit()->get<cv::Mat>() = cv::Mat::zeros(imageFrom.rows, imageFrom.cols, CV_MAKETYPE(CV_8U,3));
             d_mask.endEdit();
		}

		for(int y=0;y<mask.rows;y++) {
			for(int x=0;x<mask.cols;x++) {
				const cv::Vec3b & pixel = mask.at<cv::Vec3b>(cv::Point(x,y));

				if (pixel[0] != 0 || pixel[1] != 0 || pixel[2] != 0) {
					imageDest.at<cv::Vec3b>(cv::Point(x,y)) = pixel;
				}
			}
		}
	}

    void paint(Vec3i color, Vec2i pos, int radius)  {
        cv::Mat & mask = d_mask.beginEdit()->get<cv::Mat>();

		if (mask.empty()) return;

		for (int i=-radius;i<radius;i++) {
			for (int j=-radius;j<radius;j++) {
                if (Vec2i(i,j).norm() > radius) continue;
				if (pos[0] + i < 0) continue;
				if (pos[0] + i >= mask.cols) continue;
				if (pos[1] + j < 0) continue;
				if (pos[1] + j >= mask.rows) continue;

				mask.at<cv::Vec3b>(cv::Point(pos[0] + i,pos[1] + j)) = cv::Vec3b(color[0],color[1],color[2]);
			}
		}
		d_mask.endEdit();
	}

	int m_state;
};

}
