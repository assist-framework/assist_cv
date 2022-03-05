#pragma once

#include <opencvplugin/BaseOpenCVTracker.h>

#include <opencv2/highgui.hpp>

#include <opencv2/opencv.hpp>
#include <sofa/core/ObjectFactory.h>

namespace sofa {

namespace opencvplugin {

namespace tracker {

/*!
 * \class OpenCVContourTracker
 * \brief Component for contour detection
 */
class OpenCVContourTracker : public BaseOpenCVTracker {

public:
	
    SOFA_CLASS(OpenCVContourTracker, BaseOpenCVTracker) ;
	
	Data<int> d_contour;
    Data<ImageData> d_image;

    DataCallback c_callback;

	/*!
	 * \fn OpenCVContourTracker ()
	 * \brief Component constructor
	 */
	OpenCVContourTracker()
	: d_contour( initData(&d_contour, -1,"contour", "this"))
    , d_image(initData(&d_image, "image", "this")) {
        c_callback.addInputs({&d_image,&d_contour});
        c_callback.addCallback(std::bind(&OpenCVContourTracker::update,this));
	}
	
	
	/*!
	 * \fn void update ()
	 * \brief find the contour in the loaded image
	 */
	void update() {
		if (d_image.getValue().getImage().empty()) return;

		std::vector<std::vector<cv::Point> > contours;

		cv::Mat imageDest;
		copyToGray(d_image.getValue().getImage(),imageDest);

        cv::findContours( imageDest, contours, cv::RETR_LIST, cv::CHAIN_APPROX_NONE);

        sofa::type::vector<type::Vector2> & out = *d_out.beginEdit();
		out.clear();
		if (d_contour.getValue() < 0) {
			for (unsigned c=0;c<contours.size();c++) {
				std::vector<cv::Point> & contour_c = contours[c];

				for (unsigned i=0;i<contour_c.size();i++) {
					cv::Point & tp = contour_c[i];
					out.push_back(type::Vector2(tp.x,tp.y));
				}
			}
        } else if (d_contour.getValue() < (int) contours.size()) {
            for (unsigned i=0;i<contours[d_contour.getValue()].size();i++) {
                cv::Point & tp = contours[d_contour.getValue()][i];
                out.push_back(type::Vector2(tp.x,tp.y));
            }
		}

		d_out.endEdit();
	}


};


}

}

}
