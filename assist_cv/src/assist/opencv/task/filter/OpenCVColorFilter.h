#pragma once

#include <assist/opencv/task/BaseOpenCVFilter.h>

#include <opencv2/highgui.hpp>

#include <opencv2/opencv.hpp>
#include <assist/core/ObjectFactory.h>
#include <assist/opencv/data/BaseOpenCVData.h>
#include <assist/opencv/data/OpenCVImageData.h>

namespace assist::opencv::filter {

/*!
* \class OpenCVColorFilter
* \brief Replace pixels inside or outside an RGB color interval (1-, 3-, or 4-channel 8-bit images).
*/
class OpenCVColorFilter : public BaseOpenCVFilter {
public:
    static const char* getDescription() {
        return "Replace pixels inside or outside a selected color range in grayscale, BGR or BGRA images.";
    }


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
    : p_colorMin(_init(TrackBar3(Vector3(0,0,0)), "color_min", "Minimum accepted channel values in R,G,B order (grayscale uses first value)"))
    , p_colorMax(_init(TrackBar3(Vector3(255,255,255)), "color_max", "Maximum accepted channel values in R,G,B order (grayscale uses first value)"))
    , p_changeInside(_init(true, "changeInside", "Replace pixels inside the configured color interval"))
    , p_colorInside(_init(Vec4i(255,255,255,255), "colorInside",  "Replacement color for selected pixels, in R,G,B,A order"))
    , p_changeOutside(_init(false, "changeOutside", "Replace pixels outside the configured color interval"))
    , p_colorOutside(_init(Vec4i(0,0,0,255), "colorOutside", "Replacement color for nonselected pixels, in R,G,B,A order")) {
        addInputModification({&p_colorMin,&p_colorMax,&p_changeInside,&p_colorInside,&p_changeOutside,&p_colorOutside});
	}
    ~OpenCVColorFilter() override {
        get_modification_policy().delInput(&p_colorMin);
        get_modification_policy().delInput(&p_colorMax);
        get_modification_policy().delInput(&p_changeInside);
        get_modification_policy().delInput(&p_colorInside);
        get_modification_policy().delInput(&p_changeOutside);
        get_modification_policy().delInput(&p_colorOutside);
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
