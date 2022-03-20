#pragma once

#include <opencvplugin/BaseOpenCVFilter.h>

#include <opencv2/highgui.hpp>

#include <opencv2/opencv.hpp>
#include <sofa/core/ObjectFactory.h>

namespace sofa {

namespace opencvplugin {

namespace filter {

/*!
* \class OpenCVMask
* \brief get mask from thresholded image
*/
class OpenCVMask : public BaseOpenCVFilter {    
public:
	SOFA_CLASS(OpenCVMask,BaseOpenCVFilter);

    Data<uchar> d_threshold ;
    DataCallback c_threshold ;
	/*!
	* \fn OpenCVMask ()
	* \brief Constructor
	*/
    OpenCVMask()
        : d_threshold (initData(&d_threshold, (uchar)10, "threshold", "threshold for masking"))
    {
        c_threshold.addInputs({&d_threshold}) ;
        c_threshold.addCallback(std::bind(&OpenCVMask::update, this));
    }

	/*!
	* \fn void apply(const cv::Mat & imageFrom,cv::Mat & imageDest)
	* \brief apply filtering on image
	* \param[in] imageFrom : image to filter
	* \param[out] imageDest : filtered image
	*/
    void apply(const cv::Mat & imageFrom,cv::Mat & imageDest) {
        copyToGray(imageFrom,imageDest);
        uchar thr = d_threshold.getValue() ;
        for (int i = 0 ; i < imageDest.rows ; ++i) {
            for (int j = 0 ; j < imageDest.cols ; ++j) {
                if (imageDest.at<uchar>(i, j) > thr) {
                    imageDest.at<uchar>(i, j) = 255 ;
                }
            }
        }
	}
};

}

}

}
