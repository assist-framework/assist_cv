#pragma once

#include <opencvplugin/BaseOpenCVFilter.h>

#include <opencv2/highgui.hpp>

#include <opencv2/opencv.hpp>
#include <sofa/core/objectmodel/MouseEvent.h>
#include <sofa/core/ObjectFactory.h>

namespace sofa {

namespace opencvplugin {

namespace filter {


class OpenCVPaintFilter : public BaseOpenCVFilter {
public:
	
	SOFA_CLASS (OpenCVPaintFilter, BaseOpenCVFilter) ;

	Data<TrackBar3> d_color;
	Data<TrackBar> d_radius;
	Data<ImageData> d_mask;
	DataCallback c_mask;

	/**
	* @brief Constructor
	*/
	OpenCVPaintFilter()
	: d_color(initData(&d_color, TrackBar3(type::Vector3(0,255,0)), "color", "masked color"))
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
		const cv::Mat & mask = d_mask.getValue().getImage();

		if (mask.empty()) {
			d_mask.beginEdit()->getImage() = cv::Mat::zeros(imageFrom.rows, imageFrom.cols, CV_MAKETYPE(CV_8U,3));
//            d_mask.endEdit();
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

	void paint(type::Vec3i color, type::Vec2i pos, int radius)  {
		cv::Mat & mask = d_mask.beginEdit()->getImage();

		if (mask.empty()) return;

		for (int i=-radius;i<radius;i++) {
			for (int j=-radius;j<radius;j++) {
				if (type::Vec2i(i,j).norm() > radius) continue;
				if (pos[0] + i < 0) continue;
				if (pos[0] + i >= mask.cols) continue;
				if (pos[1] + j < 0) continue;
				if (pos[1] + j >= mask.rows) continue;

				mask.at<cv::Vec3b>(cv::Point(pos[0] + i,pos[1] + j)) = cv::Vec3b(color[0],color[1],color[2]);
			}
		}
		d_mask.endEdit();
	}

	void handleEvent(core::objectmodel::Event * e) {
		if (core::objectmodel::MouseEvent* ev = dynamic_cast<core::objectmodel::MouseEvent*>(e)) {
			if (ev->getState() == core::objectmodel::MouseEvent::LeftPressed) {
				m_state = 1;
				paint(
					type::Vec3i(
						d_color.getValue()[0],
						d_color.getValue()[1],
						d_color.getValue()[2]),
					type::Vec2i(
						ev->getPosX(),
						ev->getPosY()),
					d_radius.getValue()
				);
			} else if (ev->getState() == core::objectmodel::MouseEvent::RightPressed) {
				m_state = 2;
				paint(type::Vec3i(0,0,0),type::Vec2i(ev->getPosX(),ev->getPosY()),d_radius.getValue());
			} else if (ev->getState() == core::objectmodel::MouseEvent::LeftReleased) {
				m_state = 0;
			} else if (ev->getState() == core::objectmodel::MouseEvent::RightReleased) {
				m_state = 0;
			} else if (m_state == 1) {
				paint(
					type::Vec3i(
						d_color.getValue()[0],
						d_color.getValue()[1],
						d_color.getValue()[2]),
					type::Vec2i(
						ev->getPosX(),
						ev->getPosY()),
					d_radius.getValue()
				);
			} else if (m_state == 2) {
				paint(
					type::Vec3i(0,0,0),
					type::Vec2i(
						ev->getPosX(),
						ev->getPosY()),
					d_radius.getValue()
				);
			}
		}
	}

	int m_state;
};

}

}

}
