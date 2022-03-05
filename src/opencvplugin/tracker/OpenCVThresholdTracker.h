#pragma once

#include <opencvplugin/BaseOpenCVTracker.h>

#include <opencv2/highgui.hpp>

#include <opencv2/opencv.hpp>
#include <sofa/core/ObjectFactory.h>

namespace sofa {

namespace opencvplugin {

namespace tracker {

/*!
 * \class OpenCVThresholdTracker
 * \brief Component for contour detection
 */
class OpenCVThresholdTracker : public BaseOpenCVTracker {

public:
	
    SOFA_CLASS(OpenCVThresholdTracker, BaseOpenCVTracker) ;
	
    Data<ImageData> d_image;
    Data<int> d_threshold_value;
    Data<int> d_threshold_type;

    DataCallback c_callback;

	/*!
	 * \fn OpenCVThresholdTracker ()
	 * \brief Component constructor
	 */
	OpenCVThresholdTracker()
	: d_image(initData(&d_image, "image", "this"))
	, d_threshold_value( initData(&d_threshold_value,0, "value", "threshold value"))
	, d_threshold_type( initData(&d_threshold_type,0, "threshold_type", "threshold type"))
    {
        c_callback.addInputs({&d_image});
        c_callback.addCallback(std::bind(&OpenCVThresholdTracker::update,this));
	}
	
	
	/*!
	 * \fn void update ()
	 * \brief find the contour in the loaded image
	 */
	void update() {
		if (d_image.getValue().getImage().empty()) return;

		std::vector<cv::Point> points;

		cv::Mat imageDest;
		copyToGray(d_image.getValue().getImage(),imageDest);

        int const max_BINARY_value = 255;

        cv::threshold( imageDest, imageDest, d_threshold_value.getValue(), max_BINARY_value,d_threshold_type.getValue() );
        cv::findNonZero(imageDest, points);

        sofa::type::vector<type::Vector2> & out = *d_out.beginEdit();
		out.clear();

		for(auto pt : points)
        {
            out.push_back(type::Vector2(pt.x, pt.y));
        }


		d_out.endEdit();
	}


};


}

}

}
