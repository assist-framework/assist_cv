#pragma once

#include <opencvplugin/BaseOpenCVFilter.h>

#include <opencv2/highgui.hpp>

#include <opencv2/opencv.hpp>
#include <sofa/core/ObjectFactory.h>

namespace sofa {

namespace opencvplugin {

namespace filter {

/*!
* \class OpenCVColorFilter
* \brief Color filtering component
*/
class OpenCVColorFilter : public BaseOpenCVFilter {

public:

	SOFA_CLASS(OpenCVColorFilter,BaseOpenCVFilter);

	Data<TrackBar3> d_colorMin;
	Data<TrackBar3> d_colorMax;
	Data<bool> d_changeInside;
	Data<type::Vec4i> d_colorInside;
	Data<bool> d_changeOutside;
	Data<type::Vec4i> d_colorOutside;

	DataCallback c_update;

	/*!
	* \fn OpenCVColorFilter ()
	* \brief Constructor
	*/
	OpenCVColorFilter()
	: d_colorMin(initData(&d_colorMin, TrackBar3(type::Vector3(0,0,0)), "color_min", ""))
	, d_colorMax(initData(&d_colorMax, TrackBar3(type::Vector3(255,255,255)), "color_max", ""))
	, d_changeInside(initData(&d_changeInside, true, "changeInside", ""))
	, d_colorInside(initData(&d_colorInside, type::Vec4i(255,255,255,255), "colorInside",  ""))
	, d_changeOutside(initData(&d_changeOutside, false, "changeOutside", ""))
    , d_colorOutside(initData(&d_colorOutside,  type::Vec4i(0,0,0,255), "colorOutside", "")) {
        c_update.addInputs({&d_colorMin,&d_colorMax,&d_changeInside,&d_colorInside,&d_changeOutside,&d_colorOutside});
        c_update.addCallback(std::bind(&OpenCVColorFilter::update,this));

        d_colorMin.setGroup("Filter");
        d_colorMax.setGroup("Filter");
        d_changeInside.setGroup("Filter");
        d_colorInside.setGroup("Filter");
        d_changeOutside.setGroup("Filter");
        d_colorOutside.setGroup("Filter");
	}

	/*!
	* \fn void apply(cv::Mat & image) 
	* \brief apply color filtering on image
	* \param[out] image : filtered image
	*/
	template<class T>
    void apply(cv::Mat & image, T out, T in) {
		for(int y=0;y<image.rows;y++) {
			for(int x=0;x<image.cols;x++) {
				T & pixel = image.at<T>(cv::Point(x,y));

				int r = pixel[2]; // image loaded in bgr
				int g = pixel[1];
				int b = pixel[0];

				if (r>=d_colorMin.getValue()[0] && r<=d_colorMax.getValue()[0] &&
					g>=d_colorMin.getValue()[1] && g<=d_colorMax.getValue()[1] &&
					b>=d_colorMin.getValue()[2] && b<=d_colorMax.getValue()[2]) {
					if (d_changeInside.getValue()) 
						pixel = in;
				} else {
					if (d_changeOutside.getValue()) 
						pixel = out;
				}
			}
		}
	}

    /*!
    * \fn void apply(cv::Mat & image)
    * \brief apply color filtering on image
    * \param[out] image : filtered image
    */
    void apply_uchar(cv::Mat & image, uchar out, uchar in) {
        for(int y=0;y<image.rows;y++) {
            for(int x=0;x<image.cols;x++) {
                uchar & pixel = image.at<uchar>(cv::Point(x,y));

                if (pixel>=d_colorMin.getValue()[0] && pixel<=d_colorMax.getValue()[0]) {
                    if (d_changeInside.getValue())
                        pixel = in;
                } else {
                    if (d_changeOutside.getValue())
                        pixel = out;
                }
            }
        }
    }



	/*!
	* \fn void apply(const cv::Mat & imageFrom,cv::Mat & imageDest)
	* \brief apply filtering on image
	* \param[in] imageFrom : image to filter
	* \param[out] imageDest : filtered image
	*/
    void apply(const cv::Mat & imageFrom,cv::Mat & imageDest) override {
		imageFrom.copyTo(imageDest);

        if (imageDest.channels() == 1) apply_uchar(imageDest,
                                                    uchar(d_colorOutside.getValue()[2]),
                                                    uchar(d_colorInside.getValue()[2]));
        if (imageDest.channels() == 3) apply<cv::Vec3b>(imageDest,
                                                        cv::Vec3b(d_colorOutside.getValue()[2],d_colorOutside.getValue()[1],d_colorOutside.getValue()[0]),
                                                        cv::Vec3b(d_colorInside.getValue()[2],d_colorInside.getValue()[1],d_colorInside.getValue()[0]));
        else if (imageDest.channels() == 4) apply<cv::Vec4b>(imageDest,
                                                             cv::Vec4b(d_colorOutside.getValue()[2],d_colorOutside.getValue()[1],d_colorOutside.getValue()[0],d_colorOutside.getValue()[3]),
                                                             cv::Vec4b(d_colorInside.getValue()[2],d_colorInside.getValue()[1],d_colorInside.getValue()[0],d_colorOutside.getValue()[3]));
	}
};

}

}

}
