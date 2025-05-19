#pragma once

#include <assist/opencv/task/BaseOpenCVFilter.h>

#include <opencv2/highgui.hpp>

#include <opencv2/opencv.hpp>
#include <assist/core/ObjectFactory.h>

namespace assist::opencv::filter {

/*!
* \class OpenCVColorFilter
* \brief Color filtering component
*/
class OpenCVColorFilter : public BaseOpenCVFilter {
public:

    core::Params<TrackBar3> p_colorMin;
    core::Params<TrackBar3> p_colorMax;
    core::Params<bool> p_changeInside;
    core::Params<Vec4i> p_colorInside;
    core::Params<bool> p_changeOutside;
    core::Params<Vec4i> p_colorOutside;

	/*!
	* \fn OpenCVColorFilter ()
	* \brief Constructor
	*/
	OpenCVColorFilter()
    : p_colorMin(initParams(&p_colorMin, TrackBar3(Vector3(0,0,0)), "color_min", ""))
    , p_colorMax(initParams(&p_colorMax, TrackBar3(Vector3(255,255,255)), "color_max", ""))
    , p_changeInside(initParams(&p_changeInside, true, "changeInside", ""))
    , p_colorInside(initParams(&p_colorInside, Vec4i(255,255,255,255), "colorInside",  ""))
    , p_changeOutside(initParams(&p_changeOutside, false, "changeOutside", ""))
    , p_colorOutside(initParams(&p_colorOutside,  Vec4i(0,0,0,255), "colorOutside", "")) {
        auto callback = [this]() {
            if (m_localTask->isRequirementMet())
                m_localTask->execute(NULL);
        };

        p_colorMin.addCallback(callback);
        p_colorMax.addCallback(callback);
        p_changeInside.addCallback(callback);
        p_colorInside.addCallback(callback);
        p_changeOutside.addCallback(callback);
        p_colorOutside.addCallback(callback);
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

                if (r>=p_colorMin.getValue()[0] && r<=p_colorMax.getValue()[0] &&
                    g>=p_colorMin.getValue()[1] && g<=p_colorMax.getValue()[1] &&
                    b>=p_colorMin.getValue()[2] && b<=p_colorMax.getValue()[2]) {
                    if (p_changeInside.getValue())
						pixel = in;
				} else {
                    if (p_changeOutside.getValue())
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

                if (pixel>=p_colorMin.getValue()[0] && pixel<=p_colorMax.getValue()[0]) {
                    if (p_changeInside.getValue())
                        pixel = in;
                } else {
                    if (p_changeOutside.getValue())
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
                                                    uchar(p_colorOutside.getValue()[2]),
                                                    uchar(p_colorInside.getValue()[2]));
        if (imageDest.channels() == 3) apply<cv::Vec3b>(imageDest,
                                                        cv::Vec3b(p_colorOutside.getValue()[2],p_colorOutside.getValue()[1],p_colorOutside.getValue()[0]),
                                                        cv::Vec3b(p_colorInside.getValue()[2],p_colorInside.getValue()[1],p_colorInside.getValue()[0]));
        else if (imageDest.channels() == 4) apply<cv::Vec4b>(imageDest,
                                                             cv::Vec4b(p_colorOutside.getValue()[2],p_colorOutside.getValue()[1],p_colorOutside.getValue()[0],p_colorOutside.getValue()[3]),
                                                             cv::Vec4b(p_colorInside.getValue()[2],p_colorInside.getValue()[1],p_colorInside.getValue()[0],p_colorOutside.getValue()[3]));
	}
};

}
